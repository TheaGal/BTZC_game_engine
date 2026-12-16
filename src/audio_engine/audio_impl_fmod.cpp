#include "audio_impl_fmod.h"

#include "api/core/inc/fmod.hpp"
#include "api/core/inc/fmod_common.h"
#include "api/core/inc/fmod_errors.h"
#include "btlogger.h"
#include "btzc_game_engine.h"
#include "util.h"

#include <cassert>
#include <stdexcept>

#define ERRCHECK(_result) _error_check(_result, __FILE__, __LINE__)


namespace
{

void _error_check(FMOD_RESULT result, char const* file, int32_t line)
{
    // @NOTE: ignore invalid handle bc it just means that an FMOD channel is finished playing, so it
    //        got invalidated. will delete during next update, so no worries.
    //
    //        see reference: https://qa.fmod.com/t/manage-invalid-handle-channel-correctly/20277/2
    //
    //          -Thea 2026/12/15

    if (result != FMOD_OK && result != FMOD_ERR_INVALID_HANDLE)
    {
        BT_ERRORF("FMOD :: %s:%d\n\t%s", file, line, FMOD_ErrorString(result));
        assert(false);
    }
}

}  // namespace


BT::audio::impl::Audio_impl_FMOD::Audio_impl_FMOD()
{
    ERRCHECK(FMOD::System_Create(&m_system));

    auto init_mode{ FMOD_INIT_NORMAL | FMOD_INIT_3D_RIGHTHANDED };
    if constexpr (false)
    {   // Enable profiling.
        init_mode |= FMOD_INIT_PROFILE_ENABLE;
    }

    ERRCHECK(m_system->init(k_max_channels, init_mode, nullptr));

    m_alive_channels.reserve(k_max_channels);
}

BT::audio::impl::Audio_impl_FMOD::~Audio_impl_FMOD()
{
    ERRCHECK(m_system->release());
}

void BT::audio::impl::Audio_impl_FMOD::update()
{
    // BT::date_deadline(2026, 11, 30);  // @THEA: the below did have errors!! but now the way that key value pairs are erased in the used channels are better... perhaps. will have to see if there's still an error by this date
    // @NOTE: 2026/11/29, there was an error. i think this needs something more robust or something? there def needs to be some kind of crash case
    // @NOTE: 2026/12/15, there was an error, but after looking it up, the invalid handle error is supposed to show up when a channel finishes playing a sound. so just delete if that happens and ignore for the time being. you shouldn't get anymore errors, but if you do by that deadline, then wtf idk what to do.
    BT::date_deadline(2026, 12, 30);

    // Unload unused channels.
    std::vector<channel_key_t> stopped_channel_keys;
    for (auto it = m_alive_channels.begin(); it != m_alive_channels.end(); it++)
    {
        bool is_playing;

        FMOD_RESULT const result{ it->second.fmod_channel->isPlaying(&is_playing) };
        ERRCHECK(result);

        if (!is_playing || result == FMOD_ERR_INVALID_HANDLE)
        {
            stopped_channel_keys.emplace_back(it->first);
        }
    }
    for (channel_key_t const key : stopped_channel_keys)
        m_alive_channels.erase(key);

    // Tick update for FMOD.
    ERRCHECK(m_system->update());
}

void BT::audio::impl::Audio_impl_FMOD::set_master_db(float_t const db)
{
    FMOD::ChannelGroup* master_channel_grp{ nullptr };
    ERRCHECK(m_system->getMasterChannelGroup(&master_channel_grp));

    master_channel_grp->setVolume(db_to_volume(db));
}

float_t BT::audio::impl::Audio_impl_FMOD::get_master_db() const
{
    FMOD::ChannelGroup* master_channel_grp{ nullptr };
    ERRCHECK(m_system->getMasterChannelGroup(&master_channel_grp));

    float_t vol;
    master_channel_grp->getVolume(&vol);
    return volume_to_db(vol);
}

void BT::audio::impl::Audio_impl_FMOD::set_3d_listener_trans(vec3 const pos, vec3 const forward)
{
    // Calc perpendicular up for `forward`.
    constexpr vec3 k_world_up{ 0, 1, 0 };

    vec3 right;
    glm_vec3_cross(const_cast<float_t*>(forward), const_cast<float_t*>(k_world_up), right);

    vec3 perpendicular_up;
    glm_vec3_crossn(right, const_cast<float_t*>(forward), perpendicular_up);

    // Send to FMOD.
    FMOD_VECTOR fmod_pos{ pos[0], pos[1], pos[2] };
    static FMOD_VECTOR const k_fmod_velo{ 0, 0, 0 };
    FMOD_VECTOR fmod_forward{ forward[0], forward[1], forward[2] };
    FMOD_VECTOR const fmod_up{ perpendicular_up[0], perpendicular_up[1], perpendicular_up[2] };

    ERRCHECK(m_system->set3DListenerAttributes(0,
                                               &fmod_pos,
                                               &k_fmod_velo,
                                               &fmod_forward,
                                               &fmod_up));
}

void BT::audio::impl::Audio_impl_FMOD::load_snd(snd_key_t key,
                                                std::string const& snd_name,
                                                bool is_3d,
                                                bool is_looping,
                                                bool stream)
{
    FMOD_MODE mode{ FMOD_DEFAULT };
    mode |= is_3d ? FMOD_3D : FMOD_2D;
    mode |= is_looping ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;
    mode |= stream ? FMOD_CREATESTREAM : FMOD_CREATECOMPRESSEDSAMPLE;

    FMOD::Sound* sound{ nullptr };
    ERRCHECK(m_system->createSound((BTZC_GAME_ENGINE_ASSET_AUDIO_PATH + snd_name).c_str(),
                                   mode,
                                   nullptr,
                                   &sound));

    if (!sound)
    {
        BT_ERRORF("Could not create sound \"%s\"", snd_name.c_str());
        assert(false);
    }

    auto [_, success] = m_loaded_snds.emplace(key, sound);

    if (!success)
    {
        BT_ERRORF("Created sound \"%s\", however emplace failed.", snd_name.c_str());
        assert(false);
    }
}

void BT::audio::impl::Audio_impl_FMOD::unload_snd(snd_key_t key)
{
    ERRCHECK(m_loaded_snds.at(key)->release());
    m_loaded_snds.erase(key);
}

bool BT::audio::impl::Audio_impl_FMOD::is_snd_loaded(snd_key_t key) const
{
    return (m_loaded_snds.find(key) != m_loaded_snds.end());
}

bool BT::audio::impl::Audio_impl_FMOD::is_snd_used_anywhere(snd_key_t key) const
{
    for (auto const& [_, alive_channel] : m_alive_channels)
    {
        if (alive_channel.using_snd_key == key)
            return true;
    }

    return false;
}

bool BT::audio::impl::Audio_impl_FMOD::is_snd_3d(snd_key_t key) const
{
    FMOD_MODE mode;
    ERRCHECK(m_loaded_snds.at(key)->getMode(&mode));
    return (mode & FMOD_3D);
}

BT::audio::channel_key_t BT::audio::impl::Audio_impl_FMOD::play_snd_paused(snd_key_t key)
{
    FMOD::Channel* channel{ nullptr };
    ERRCHECK(m_system->playSound(m_loaded_snds.at(key), nullptr, true, &channel));
    assert(channel != nullptr);  // @THEA: hopefully instead of the channel pointer pointing to
                                 // <invalid address> in later errors this will catch it?

    assert(m_alive_channels.bucket_count() == k_max_channels);
    if (m_alive_channels.size() == m_alive_channels.bucket_count())
        throw std::runtime_error("Going to emplace another channel when they're already at max!!!");

    auto channel_key{ m_next_key++ };
    static size_t s_debug_num_active_chan_emplaces{ 0 };  // @DEBUG
    m_alive_channels.emplace(channel_key,
                             Alive_channel{ .using_snd_key = key, .fmod_channel = channel });

    s_debug_num_active_chan_emplaces++;  // @DEBUG
    if (s_debug_num_active_chan_emplaces >= k_max_channels - 10)  // @DEBUG
        BT_WARNF("it's getting close maybe?? s_debug_num_active_chan_emplaces: %zu",
                 s_debug_num_active_chan_emplaces);

    return channel_key;
}

void BT::audio::impl::Audio_impl_FMOD::set_channel_3d_props(channel_key_t key,
                                                            vec3 const pos,
                                                            vec3 const velo)
{
    FMOD_VECTOR fmod_pos{ pos[0], pos[1], pos[2] };
    FMOD_VECTOR fmod_velo{ velo[0], velo[1], velo[2] };
    ERRCHECK(m_alive_channels.at(key).fmod_channel->set3DAttributes(&fmod_pos, &fmod_velo));
}

void BT::audio::impl::Audio_impl_FMOD::set_channel_volume(channel_key_t key, float_t db)
{
    ERRCHECK(m_alive_channels.at(key).fmod_channel->setVolume(db_to_volume(db)));
}

void BT::audio::impl::Audio_impl_FMOD::set_channel_paused(channel_key_t key, bool is_paused)
{
    ERRCHECK(m_alive_channels.at(key).fmod_channel->setPaused(is_paused));
}
