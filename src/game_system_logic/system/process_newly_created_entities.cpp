#include "process_newly_created_entities.h"

#include "btglm.h"
#include "entt/entity/fwd.hpp"
#include "entt/entity/registry.hpp"
#include "game_system_logic/component/character_movement.h"
#include "game_system_logic/component/cpu_enemy_awareness.h"
#include "game_system_logic/component/lifetime.h"
#include "game_system_logic/entity_container.h"
#include "service_finder/service_finder.h"

#include <tracy/Tracy.hpp>


namespace
{

using namespace BT;

void set_char_mvt_input_mode(entt::registry& reg)
{
    using mvt_mode_t = component::Character_mvt_animated_state::Input_mvt_state::Mode;

    for (auto&& [_, __, char_mvt_anim_state] :
         reg.view<component::Newly_created_tag,
                  component::Player_character,
                  component::Character_mvt_animated_state>()
             .each())
    {
        char_mvt_anim_state.input_mvt_state.mode = mvt_mode_t::MODE_PLAYER_CHAR;
    }

    for (auto&& [_, __, char_mvt_anim_state] :
         reg.view<component::Newly_created_tag,
                  component::CPU_enemy_awareness,
                  component::Character_mvt_animated_state>()
             .each())
    {
        char_mvt_anim_state.input_mvt_state.mode = mvt_mode_t::MODE_CPU_CHAR;
    }
}

}  // namespace


void BT::system::process_newly_created_entities()
{
    ZoneScoped;

    auto& entity_container{ service_finder::find_service<Entity_container>() };
    auto& reg{ entity_container.get_ecs_registry() };

    // On-create processes.
    set_char_mvt_input_mode(reg);

    // Mark all entities as processed of newly created!
    reg.clear<component::Newly_created_tag>();
}
