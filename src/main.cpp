#include "audio_engine/audio_engine.h"
#include "audio_engine/util.h"
#include "btdatecheck.h"
#include "btuuid.h"
#include "btzc_game_engine.h"
#include "btglm.h"
#include "game_system_logic/component/component_registry.h"
#include "game_system_logic/entity_container.h"
#include "game_system_logic/system/animator_driven_hitcapsule_sets_update.h"
#include "game_system_logic/system/character_broadcast_attack_msg_to_enemies.h"
#include "game_system_logic/system/convert_atk_to_deathblow.h"
#include "game_system_logic/system/cpu_character_enemy_detection.h"
#include "game_system_logic/system/cpu_character_world_space_input.h"
#include "game_system_logic/system/follow_camera_position_update.h"
#include "game_system_logic/system/hitcapsule_attack_processing.h"
#include "game_system_logic/system/imgui_render_transform_hierarchy_window.h"
#include "game_system_logic/system/input_controlled_character_movement.h"
#include "game_system_logic/system/perilous_signal.h"
#include "game_system_logic/system/player_character_lock_onto_target.h"
#include "game_system_logic/system/player_character_world_space_input.h"
#include "game_system_logic/system/process_character_has_died.h"
#include "game_system_logic/system/process_finish_deathblow.h"
#include "game_system_logic/system/process_physics_object_lifetime.h"
#include "game_system_logic/system/process_receive_attack_events.h"
#include "game_system_logic/system/process_ui_interfaces.h"
#include "game_system_logic/system/propagate_changed_transforms.h"
#include "game_system_logic/system/rail_line_editor_update.h"
#include "game_system_logic/system/rail_line_rider_update.h"
#include "game_system_logic/system/tick_sim_char_mvt_animator.h"
#include "game_system_logic/system/update_camera_billboards.h"
#include "game_system_logic/system/update_light_transforms.h"
#include "game_system_logic/system/write_entity_transforms_from_physics.h"
#include "game_system_logic/system/write_render_transforms.h"
#include "game_system_logic/world/scene_loader.h"
#include "game_system_logic/world/world_properties.h"
#include "btlogger.h"
#include "physics_engine/physics_engine.h"
#include "physics_engine/physics_object.h"
#include "physics_engine/raycast_helper.h"
#include "settings/settings.h"
#include "tests/test_runner.h"
#include "timer/timer.h"
#include "timer/watchdog_timer.h"
#include "txp_renderer_public.h"
#include "ui_interface/hp_w_posture_ui.h"
#include "ui_interface/ninsatsu.h"
#include "ui_interface/target_lockon_reticle_ui.h"
#include "ui_interface/you_died.h"

#include <chrono>
#include <cstdint>
#include <thread>
#include <tracy/Tracy.hpp>


#define IMPLEMENT_THIS 0


int main(int argc, char* argv[])
{
    BT::Timer startup_timer;
    startup_timer.start_timer();

    BT_INFO(
        "================================================================================\n"
        "===-=-=-=-=-=-=-=-=-=-=-=-        BTZC  ENGINE        -=-=-=-=-=-=-=-=-=-=-=-===\n"
        "================================================================================\n");

    // Gather settings.
    struct Cmdline_arg_settings
    {
        bool is_editor_mode{ false };
    } cmdline_arg_settings;

    for (int i = 1; i < argc; i++)
    {
        std::string arg = argv[i];
        if (arg == "--kaihatu")
            cmdline_arg_settings.is_editor_mode = true;
    }

    // Setup audio engine.
    BT::audio::initialize();

    // Setup error ballback
    BT::logger::set_on_error_callback_fn([]() {
        auto snd_key = BT::audio::mark_snd_required("error.mp3", false, false, false);
        BT::audio::play_sound(snd_key, BT::audio::volume_to_db(1));
        BT::audio::unmark_snd_required(snd_key);
    });

    // Initialize program.
    BT::tests::run_all_tests();

    BT::initialize_app_settings_from_file_or_fallback_to_defaults();
    BT::App_settings const& app_settings{ BT::get_app_settings_read_handle() };

    BT::Watchdog_timer main_watchdog;

    // Setup ECS system.
    BT::component::register_all_components();
    BT::Entity_container entity_container;

    // Setup world properties.
    BT::world::World_properties_container world_properties;
    {
        auto& wprops{ world_properties.get_data_handle() };
        wprops.is_simulation_running = false;
    }
    bool dev_is_afa_editor_open{ false };

    // Load default scene.
    std::string current_scene{ "_dev_sample_scene.btscene" };
    BT::world::Scene_loader main_scene_loader;
    main_scene_loader.load_scene_additive(current_scene);

    // Setup renderer.
    TXP::Input::Input_handler input_handler;
    TXP::UI_state ui_state;

    TXP::Renderer main_renderer{
        entity_container.get_ecs_registry(),
        ui_state,
        cmdline_arg_settings.is_editor_mode,
        k_application_title_str,
        BTZC_GAME_ENGINE_ASSET_TEXTURE_PATH,
        BTZC_GAME_ENGINE_ASSET_SHADER_PATH,
        BTZC_GAME_ENGINE_ASSET_FONT_PATH,
        BTZC_GAME_ENGINE_ASSET_MODEL_PATH,
        BTZC_GAME_ENGINE_ASSET_UI_PATH,
        BTZC_GAME_ENGINE_ASSET_ANIM_FRAME_ACTIONS_PATH,
        BTZC_GAME_ENGINE_ASSET_ANIMATOR_TEMPLATES_PATH,
        [&world_properties, &main_scene_loader, &current_scene](bool flag) {
            world_properties.get_data_handle().is_simulation_running = flag;

            if (!flag)
            {
                main_scene_loader.unload_all_scenes();
                main_scene_loader.load_scene_additive(current_scene);
            }
        },
        [&world_properties]() {
            auto& wph{ world_properties.get_data_handle() };
            return wph.is_simulation_running;
        },
        [&world_properties, &main_scene_loader, &current_scene, &dev_is_afa_editor_open](
            bool flag) {
            assert(!world_properties.get_data_handle().is_simulation_running);

            main_scene_loader.unload_all_scenes();
            main_scene_loader.load_scene_additive(flag ? "_dev_animation_editor_view.btscene"
                                                       : current_scene);

            dev_is_afa_editor_open = flag;
        }
    };

    TXP::debug::set_callbacks_and_references(
        entity_container.get_ecs_registry(),
        [&entity_container]() {
            return entity_container.create_entity(BT::UUID_helper::generate_uuid());
        },
        [&entity_container](entt::entity ent) {
            entity_container.destroy_entity(entity_container.find_entity_uuid(ent));
        });

    main_renderer.add_texture("white_1x1", ".ktx2");
    main_renderer.add_texture("test_ktx_tex", ".ktx2");
    main_renderer.add_texture("grid_1m", ".ktx2");
    main_renderer.add_texture("tiles084_basecolor", ".ktx2");
    main_renderer.add_texture("tiles084_physdesc", ".ktx2");
    main_renderer.add_texture("tiles084_normal", ".ktx2");
    main_renderer.add_texture("tiles084_occlusion", ".ktx2");
    main_renderer.add_texture("FuckinAround_basecolor", ".ktx2");
    main_renderer.add_texture("FuckinAround_physdesc", ".ktx2");
    main_renderer.add_texture("FuckinAround_normal", ".ktx2");
    main_renderer.add_texture("font_msdf_pitagon_serif_regular", ".ktx2");
    main_renderer.add_texture("perilous_icon", ".ktx2");
    // main_renderer.add_material("default_mat",
    //                            "pbr",
    //                            { { "base_color_factor", "0.75 0.75 0.5 1" },
    //                              { "metallic_factor", "0.3" },
    //                              { "roughness_factor", "0.5" },
    //                              { "base_color_texture", "grid_1m" } });
    main_renderer.add_material("default_mat",
                               "pbr",
                               { { "base_color_factor", "1 1 1 1" },
                                 { "metallic_factor", "1" },
                                 { "roughness_factor", "1" },
                                 { "base_color_texture", "tiles084_basecolor" },
                                 { "physical_descriptor_texture", "tiles084_physdesc" },
                                 { "normal_texture", "tiles084_normal" },
                                 { "occlusion_texture", "tiles084_occlusion" } });
    main_renderer.add_material("SomethingUnique",
                               "pbr",
                               { { "base_color_factor", "1 1 1 1" },
                                 { "metallic_factor", "1" },
                                 { "roughness_factor", "1" },
                                 { "base_color_texture", "FuckinAround_basecolor" },
                                 { "physical_descriptor_texture", "FuckinAround_physdesc" },
                                 { "normal_texture", "FuckinAround_normal" } });
    main_renderer.add_material("ProBuilderDefault",
                               "pbr",
                               { { "base_color_factor", "0.25 0.25 0.25 1" },
                                 { "metallic_factor", "0" },
                                 { "roughness_factor", "0.3" },
                                 { "base_color_texture", "grid_1m" } });
    main_renderer.add_material("large_grid_mat",
                               "pbr",
                               { { "base_color_factor", "0.25 0.25 0.25 1" },
                                 { "metallic_factor", "0" },
                                 { "roughness_factor", "0.3" },
                                 { "base_color_texture", "grid_1m" },
                                 { "uv_offset_tiling", "0 0 100 100" } });
    main_renderer.add_material("green_grid_mat",
                               "pbr",
                               { { "base_color_factor", "0.1 0.5 0.1 1" },
                                 { "metallic_factor", "0" },
                                 { "roughness_factor", "0.75" },
                                 { "base_color_texture", "grid_1m" } });
    main_renderer.add_material("__gradient_mat",
                               "gradient",
                               { { "image", "__hdr_draw_image_color" } });
    main_renderer.add_material("perilous_icon_mat",
                               "pbr",
                               { { "base_color_factor", "1 1 1 1" },
                                 { "metallic_factor", "0" },
                                 { "roughness_factor", "0" },
                                 { "base_color_texture", "perilous_icon" } });
    main_renderer.add_material_palette("default_material_palette", { "default_mat" });
    main_renderer.add_material_palette("probuilder_material_palette", { "ProBuilderDefault" });
    main_renderer.add_material_palette("large_grid_material_palette", { "large_grid_mat" });
    main_renderer.add_material_palette("perilous_icon_material_palette", { "perilous_icon_mat" });
    main_renderer.add_model("unit_box", ".wobj", false, false);
    main_renderer.add_model("unit_plane", ".glb", false, false);
    main_renderer.add_model("unit_capsule_parts", ".glb", false, false);
    main_renderer.add_model("material_viewer_ball", ".glb", false, false);
    main_renderer.add_model("probuilder_example", ".wobj", false, false);
    main_renderer.add_model("simple_combat_char", ".glb", true, true);
    main_renderer.add_model("rail_line_editor_gizmo", ".wobj", false, false);
    main_renderer.add_model("floor_compass", ".glb", false, false);
    main_renderer.add_model("rails", ".wobj", false, false);
    main_renderer.add_model("FuckinAround", ".glb", false, false);
    main_renderer.add_model("building_modular_kit", ".glb", false, false);

    main_renderer.build();

    BT::get_app_settings_read_handle().send_settings_to_renderer(main_renderer);

    main_renderer.set_imgui_build_contents_callback([]() {
        BT::system::imgui_render_transform_hierarchy_window(false);
    });
    TXP::Skeletal_animator::set_func_callbacks(
        [](std::string const& snd_name, vec3 const pos, float_t volume) {
            auto snd_key{ BT::audio::mark_snd_required(snd_name, true, false, false) };
            BT::audio::play_sound_3d(snd_key, pos, BT::audio::volume_to_db(volume));
            BT::audio::unmark_snd_required(snd_key);

            BT_TRACEF("Played sfx \"%s\" at (%.3f, %.3f, %.3f)",
                      snd_name.c_str(),
                      pos[0],
                      pos[1],
                      pos[2]);

            TXP::debug::emplace_debug_line_based_capsule(pos, pos, 1, vec4{ 1, 0, 0.2, 1 }, 0.25f);
        },
        [](std::string const& snd_name, float_t volume) {
            auto snd_key{ BT::audio::mark_snd_required(snd_name, false, false, false) };
            BT::audio::play_sound(snd_key, BT::audio::volume_to_db(volume));
            BT::audio::unmark_snd_required(snd_key);

            BT_TRACEF("Played sfx \"%s\" as 2d", snd_name.c_str());
        },
        []() {
            BT::system::signal_perilous();
        });

    BT::ui_ifc::Hp_w_posture hp_w_posture_ui{ ui_state };
    BT::ui_ifc::Target_lockon_reticle_ui target_lockon_reticle_ui{ ui_state };
    BT::ui_ifc::Ninsatsu ninsatsu_ui{ ui_state };
    BT::ui_ifc::You_died you_died_ui{ ui_state };

    constexpr bool k_show_debug_camera_guide{ false };
    if constexpr (k_show_debug_camera_guide)
    {
        ui_state.canvas("debug_player_camera_guide.btui");
        ui_state.load_persistent_canvas("debug_player_camera_guide.btui");
    }

    // Setup physics engine.
    BT::Physics_engine main_physics_engine;

    BT::Raycast_helper::set_physics_engine(main_physics_engine);

    // Timer.
    BT::Timer main_timer;
    main_timer.start_timer();
    float_t time_scale{ 1 };

    // Iteration types for main loop.
    enum class Iteration_type
    {
        FIRST_RUNNING_ITERATION,
        RUNNING_ITERATION,
        TEARDOWN_ITERATION,
        EXIT_LOOP,
    };
    BT_INFO("==== ENTERING MAIN LOOP (FIRST RUNNING ITERATION) ==============");
    Iteration_type iter_type{ Iteration_type::FIRST_RUNNING_ITERATION };

    // Main loop.
    while (iter_type != Iteration_type::EXIT_LOOP)
    {
        BT::logger::notify_start_new_mainloop_iteration();
        main_watchdog.pet();
        main_renderer.poll_input_events();

        {   // Change time scale.
            static bool s_prev_ts_decr_pressed{ false };
            static bool s_prev_ts_incr_pressed{ false };

            bool const ts_decr_pressed{
                input_handler.get_keyboard_key_state(BT_KEY_LEFT_BRACKET).pressed
            };
            bool const ts_incr_pressed{
                input_handler.get_keyboard_key_state(BT_KEY_RIGHT_BRACKET).pressed
            };

            bool changed{ false };
            if (!s_prev_ts_decr_pressed && ts_decr_pressed)
            {
                time_scale *= 0.5f;
                changed = true;
            }
            if (!s_prev_ts_incr_pressed && ts_incr_pressed)
            {
                time_scale *= 2;
                changed = true;
            }

            if (changed)
                BT_INFOF("Timescale changed to: %.3f", time_scale);

            s_prev_ts_decr_pressed = ts_decr_pressed;
            s_prev_ts_incr_pressed = ts_incr_pressed;
        }

        float_t const delta_time{
            main_physics_engine.limit_delta_time(main_timer.calc_delta_time()) * time_scale
        };

        // @NOCHECKIN: @DEBUG: Fun little sfx for audio engine.
        if (iter_type == Iteration_type::FIRST_RUNNING_ITERATION)
        {
            auto snd_key{ BT::audio::mark_snd_required(
            #ifdef TRACY_ENABLE
                #warning PROFILING IS ENABLED (a startup sound will play to indicate this)
                "tracy.mp3",  // @NOTE: always play this sound on tracy builds
            #else
                "startup_sfx.wav",
            #endif  // TRACY_ENABLE
                false,
                false,
                false) };

            BT::audio::play_sound(snd_key, BT::audio::volume_to_db(1.0f));
            BT::audio::unmark_snd_required(snd_key);
        }

        // Simulation loop.
        int32_t sim_loop_execs{ 0 };
        main_physics_engine.accumulate_delta_time(delta_time);
        while (main_physics_engine.calc_wants_to_tick() ||  // @TODO: Change the `wants_to_tick()` to something that's not the physics engine. Perhaps a simulation manager or something???  -Thea 2025/10/31
               iter_type == Iteration_type::TEARDOWN_ITERATION)  // Force one iteration if teardown.
        {
            FrameMarkStart("SIMULATION LOOP");

            // Performance measure.
            BT::Timer perf_timer;
            perf_timer.start_timer();

            constexpr float_t k_sim_delta_time{ main_physics_engine.k_simulation_delta_time };

            // Pre-physics.
            BT::system::process_physics_object_lifetime();

            TXP::Renderer::advance_afa_sim_timer(k_sim_delta_time);
            BT::system::tick_sim_char_mvt_animator();

            BT::system::rail_line_rider_update();

            BT::system::character_broadcast_attack_msg_to_enemies();
            BT::system::cpu_character_enemy_detection();

            BT::system::cpu_character_world_space_input(k_sim_delta_time);
            BT::system::player_character_world_space_input();

            BT::system::convert_atk_input_to_deathblow();
            BT::system::process_finish_deathblow();

            BT::system::process_character_has_died(k_sim_delta_time);

            BT::system::input_controlled_character_movement();

            // Physics calculations.
            main_physics_engine.update_physics();

            // Post-physics.
            BT::system::write_entity_transforms_from_physics();
            BT::system::propagate_changed_transforms();

            BT::system::player_character_lock_onto_target(k_sim_delta_time);

            BT::system::animator_driven_hitcapsule_sets_update();
            BT::system::hitcapsule_attack_processing(k_sim_delta_time);
            BT::system::process_receive_attack_events(k_sim_delta_time);

            // Audio tick.
            {
                // @TODO: make this thread safe.
                BT::date_deadline(2026, 12, 25);

                vec3 cam_position;
                vec3 cam_forward;

                auto const& main_camera{ main_renderer.get_main_camera() };

                rvec3 cam_position_r;
                main_camera.get_position(cam_position_r);
                btglm_rvec3_to_vec3(cam_position_r, cam_position);

                main_camera.get_view_direction(cam_forward);

                BT::audio::set_3d_listener_trans(cam_position, cam_forward);

                BT::audio::update();
            }

            // Performance measure.
            main_renderer.report_performance_time(TXP::PERF_TIME_TYPE_SIMULATION_LOOP,
                                                  perf_timer.calc_delta_time());

            FrameMarkEnd("SIMULATION LOOP");

            sim_loop_execs++;

            // Only run once if teardown iteration.
            if (iter_type == Iteration_type::TEARDOWN_ITERATION)
                break;
        }
        if (sim_loop_execs > 1)
            BT_ERRORF("simulation loop is fell behind (ran %d times)", sim_loop_execs);

        // Render loop.
        {
            FrameMarkStart("RENDER LOOP");

            // Make these loops separate threads (https://discord.com/channels/1563075165473083402/1582965692892839996)
            BT::date_deadline(2026, 12, 25);

            main_physics_engine.calc_interpolation_alpha();

            // Performance measure.
            BT::Timer perf_timer;
            perf_timer.start_timer();

            // Run all pre-render systems.
            BT::system::rail_line_editor_update();

            BT::system::write_render_transforms();
            BT::system::update_light_transforms();
            BT::system::follow_camera_position_update();
#if IMPLEMENT_THIS
            BT::system::update_selected_entity_debug_render_transform();
#endif // IMPLEMENT_THIS

            BT::system::process_ui_interfaces(ui_state, delta_time);

            ui_state.tick();

            BT::system::update_camera_billboards();
            BT::system::update_perilous_signal(delta_time);

            if (iter_type < Iteration_type::TEARDOWN_ITERATION)
            {
                main_renderer.set_allow_deformed_render_models(
                    world_properties.get_data_handle().is_simulation_running ||
                    dev_is_afa_editor_open);

                main_renderer.render_one_frame(delta_time, &ui_state);
            }

            // Performance measure.
            main_renderer.report_performance_time(TXP::PERF_TIME_TYPE_RENDERER_LOOP,
                                                  perf_timer.calc_delta_time());

            FrameMarkEnd("RENDER LOOP");
        }

        // Switch iteration type.
        switch (iter_type)
        {
        case Iteration_type::FIRST_RUNNING_ITERATION:
            // Turn off TRACE logging to the console.
            BT_TRACE("Setting logger to not print TRACE to console.");
            BT::logger::set_logging_print_mask(  // @TODO: @FIXME: Make bitmask support better. This sucks ass.  -Thea 2025/11/23
                BT::logger::Log_type((uint32_t)BT::logger::ALL ^ (uint32_t)BT::logger::TRACE));

            BT_INFO("==== ENTERING RUNNING ==========================================");
            iter_type = Iteration_type::RUNNING_ITERATION;

            BT_INFOF("Startup (program start to RUNNING state) took %.2fms",
                     startup_timer.calc_delta_time() * 1000.0);
            break;

        case Iteration_type::RUNNING_ITERATION:
            if (main_renderer.is_requesting_shutdown())
            {   // Enter teardown.
                main_scene_loader.unload_all_scenes();

                BT::logger::set_logging_print_mask(BT::logger::ALL);

                BT_INFO("==== ENTERING TEARDOWN =========================================");
                iter_type = Iteration_type::TEARDOWN_ITERATION;
            }
            break;

        case Iteration_type::TEARDOWN_ITERATION:
            BT_INFO("==== EXITING MAIN LOOP =========================================");
            iter_type = Iteration_type::EXIT_LOOP;
            break;

        case Iteration_type::EXIT_LOOP:
            // How did you get here? The loop should've exited.
            assert(false);
            break;
        }

        // Tick scene loader.
        main_scene_loader.process_scene_loading_requests();

        FrameMark;
    }

    // Try to fix audio popping when quitting app by fading out sound master volume.
    // UPDATE 2026/10/03: it works a lot better, but there still is one pop unfortunately. good
    //                    enough for now.  -Thea
    auto const fadeaway_audio_fn = [](float_t const total_time, uint32_t const ticks_per_second) {
        using namespace BT;

        float_t const start_vol = audio::db_to_volume(audio::get_master_db());
        float_t fadeaway_vol{ start_vol };

        do
        {
            fadeaway_vol -= total_time / ticks_per_second;

            audio::set_master_db(audio::volume_to_db(glm_max(0, fadeaway_vol)));
            audio::update();

            constexpr uint64_t k_1sec_as_ns{ 1'000'000'000 };
            std::this_thread::sleep_for(std::chrono::nanoseconds(k_1sec_as_ns / ticks_per_second));
        } while (fadeaway_vol >= 0);
    };
    fadeaway_audio_fn(1.5, 60);

    // Write final state of settings file.
    BT::get_app_settings_write_handle().load_settings_from_renderer(main_renderer);
    BT::save_app_settings_to_disk();

    // Show stats prior to cleanup.
    BT_INFOF(
        "Post-teardown statistics:\n"
        "  Num scenes                        : %i\n"
        "  Num entities                      : %i\n"
        "  Num ECS entities                  : %i\n"
        "  Num physics objects               : %i\n",
        main_scene_loader.get_num_loaded_scenes(),
        entity_container.get_num_entities(),
        entity_container.get_ecs_registry().view<entt::entity>().size(),
        main_physics_engine.get_num_physics_objects());

    return 0;
}
