## Part 1

- [x] Get the physics_engine folder to not have any .txt files (make all the .cpp files compile correctly)
    - It doesn't seem toooo difficult, but there needs to be some work on getting this to use TXP_renderer instead.

- [x] Integrate the TXP renderer.

- [x] Add in deformed render models being disabled while `is_simulation_running` is false.

- [x] Fix asserts in creating physics objects.
    - It appears to be workign.

- [x] Fix input controlled character mvt (system).
    - Ummm that was ez. Like super duper ez.

- [x] do fixing up until afa required stuff.

- [x] make orbiting cam mode for input stuff.

- [x] do animated render models implementation in txp-renderer.
- [x] include afa implementation.

- [x] Implement the new txp-renderer into here.

- [x] Add a component type that allows for string of chars to signify rail system.

- [x] Create list of transforms imgui list/window.
    - [x] For some reaosn it's crashing w imguizmo?
        - possibly wrong version?
        - after updating the imguizmo version, it's still crashing... hmmm.
        - maybe setup is missing for imguizmo specifically???
    - [x] also show root objects that have component::Transform but no component::Trasfnorm_hierarchy component.
    - [x] Now imguizmo is just plain not showing up????
        - The draw context is 0x0 size for some reason???
        - I needed to do setRect()
        - Also, to have the correct state i needed to actually use matching versions of imgui and imguizmo.
    - [x] Insert imguizmo into the actual correct windows.
        - probably as some kind of callback or a list of requests maybe??
            - like giving a transform and then requesting the information back if it changed.
            - this could allow for many different gizmos to be drawn per view for bezier curves or smth. plus, no need to include the imguizmo headers in the game engine ig??
        - [x] remove imguizmo dependency.
    - [x] Fix stuff not moving for transforms without a transform hierarchy from imguizmo move!!
- [x] Create a simple imgui inspector for the component.
- [x] fix rename todo.

- [x] Have component draw multiple models of the rails in their positions.

- [x] Implement tilt rails to go into and out of curves.

- [x] Make component for riding rail lines (essentially having a whole ass train car system)
    - [x] make the riding on curve part
    - [x] fill in info
        - need constexpr construction funcs??
    - [x] fix issues with rider transform on the line.
    - [x] make rail line editor ctor use this same info instead of the hardcoded vals
    - Incomplete, but call it for now!!

- [x] Fix construction code change not causing the rail line to change. or is it just not deleting old entities?
    - maybe need to use the create_entity() and destroy_entity() funcs in the entity container?????
    - turns out the created entities were never listed. but... now there's hidden entities that wont show up in the object list. which for the rail line is probably fine but hey idk.
        - [x] make it explicit w comment or something that the creation method is meant to not show the rails on the object list.
    - [x] fix the renderer crashing code when the rails are rebuilt.
        - ig the old, stale rails shouldn't show up in `rend_obj_cfg_view`
    - Turns out it was a bad reordering algorithm when deleting stale render objects in the renderer

- [x] deadline: performance timer in txp-renderer

- [ ] ~~deadline: input direction with keyboard~~
    - Postponed until controller support and other stuff is going to get added.

- [x] make more train cars connecting for the riding rails
    - [x] ~~have 1 master bogie per car, then 1 trailing bogie~~ have list of bogies and offsets.
    - [ ] ~~master bogie either follows desired position or master bogie one car ahead~~
        - no this wouldn't work bc the position could be very different from one master to another.
        - it'll just have to be a bunch of masters (or rather just regular bogies) trailing behind the first.
    - [x] have bogies trail one after the other
    - [x] fix bogie snapping to wrong side.
        - there is flickering when some weirdness happens w curves and bezier curves.
    - [x] have car be stationed between ~~master and trailing bogies~~ pairs of bogies

- [x] deadline: render object settings imgui (`imgui_edit__render_object_settings()`)

- [x] deadline: add in debug mesh update transform.
    - Doing a kinda temporary fix (with stubbed out func in txp-renderer)

- [x] Hook in the app settings into renderer.
    - now fullscreen is kinda (incomplete) implemented.

- [x] get app to not crash on quit anymore (so that settings can get saved).
- [x] make sure attributes update for renderer settings

- [x] record the number and ids of the open scene views into renderer settings
    - a simple number system could also be used, instead of uuids.
    - in order to do that tho, when creating a new scene view the imgui data on it would have to be deleted tho.
    - the above ^^ did not work 😭
    - OKAY: so what i'll do is just keep a list in toml of the UUID strings for the views. use `toml::array()`. use the vector length as a way to keep the strings sorted. make sure to delete the old window entries. don't try to do any reordering/sorting like currently.
- [x] open the number and ids of saved scene views on startup (or just 1 rando id by default)

- [x] automatically delete stale scene view ids from imgui.ini
- [x] double-check: do the dockspace stuff also delete?
- [x] check: what happened with the 0 size render views crash?

- [x] Reimplement btafa processing here.
    - [x] character broadcast attack msg
    - [x] cpu char enemy detection
    - [x] animator_driven_hitcapsule_sets_update
    - [x] hitcapsule_attack_processing

- [x] figure out the weird renderer.cpp:353 issue. ("@THEA: this is failing for smoe reason when doing "play simulation"")

- [x] implement debug drawing.
    - [x] Debug meshes
    - [x] BUG: it's black. why?
        - cross-compilation unit linking (same namespace and class name, but needed to be in its own anonymous namespace... does that prevent unity builds in the future??)
    - [x] BUG: it crashes when exiting simulation mode (or is that an intermittent thing??)
        - It's intermittent T-T
        - See animator_driven_hitcapsule_sets_update.cpp:28
    - [x] Debug lines.
        - [x] debug line collection data structure.
        - [x] gpu buffer for holding debug lines.
        - [x] resizing gpu buffer for debug lines.
        - [x] shader pipeline for lines
            - [x] created shader
        - [x] render pass for lines
        - [x] fixies

- [x] why cant player attack and move in the air?
    - that might've been an artifact from moving to the new editor, so we may have to reimplement the editor into txp-renderer.
    - right. now i remember. there's a bunch of "nop"s in the .btafa file. these still need to be reimplemented.
    - getting the editor up and running would be great too. that way i could compare how the old version differed from the current one.
    - [x] get btafa editor up and running.
        - [x] make sure that it's not _nearly_ as janky as a state sitting in static memory again haha.
            - still static memory but at least not that janky haha
        - [x] it clears its state when exiting the mode so???
        - [x] fix the scrolling issues
    - [x] compare to old version
        - compared, and got jump moving again. it's a little jank w the velo not getting inherited.
        - for now, just put the immediate accel to "inherit" the prev frame's velocity on the first tick of st_jump state.
        - hmm there should be an "inherit prev frame's XZ velocity" trigger huh.
    - [x] get data preview window working again
    - [x] fix saving (it's saving without the extension on accident)

- [x] make "inherit prev frame's XZ velocity" trigger so that first tick of st_jump and st_fall can use it.
    - it'll inherit the XZ velocity from the running anim or whatever was the prev tick's velocity.
    - ok so it has to use the prev prev velocity. but bc of that, it's weird and messed up. figure out why things are moving to be like that
    - it seems like things are in order so that it should be fine. are state set changes happening early? maybe they should be staged whenever they happen, then committed when `update()` happens??
    - ok, so it turns out that when doing an immediate state-set transition, the `update()` should have processed that frame first, so rerunning `update()` with the new state is great.
        - And!!! the `update()` step _does_ need to run twice since the AFA regions need to be processed before searching the jump queues to change the state-set bc which jump queues are being watched and not is computed inside those region markers.

- [x] there needs to be a way to lock onto enemies that's not just middle click
    - Alt? in sekiro the alt key was to walk, so maybe it's not that important except for whenever ongbal does the aura walk. ok maybe just right alt?
    - [x] first, the camera needs to follow the player haha
        - maybe just a simple priority camera follow me thingy????? idk
        - eh just a tag component at first then
    - [x] make component editor window for focus offset.
    - [x] there needs to be a focus position distance that's also mutated as a part of the camera system
        - kinda poopy but it's there

- [x] bugfix: get train rails and rail line rider parts to get deleted.
    - probably entity-container can hold onto a list of entities to destroy if one entity gets destroyed?
    - or! transform-hierarchy component can do that automatically!! if it detects the parent entity is gone, then destroy the thing.
    - hmmm ig since the check would have to be for all transforms instead of the ones that changed, it might have to be something that's just done inside the entity-container, but it can still use the transform-hierarchy component to access the children.
    - [x] add a system between destroying and creating entities that only runs if entities are destroyed which checks the transform hierarchy component
    - [x] adds rail lines into a transform hierarchy
    - [x] adds rail bogies/cars into a transform hierarchy

- [x] fix spelling of the "editor_conent" dir

- [x] ui pass so lines and stuff can be easily drawn onto the screen.
    - this could be used for debug stuff like for camera framing, or in the future will be used for actual, real UI (like focus positioning for locked on enemy which is needed)
    - [ ] ~~create ui helpers like `draw_line(vec2 pt1, vec2 pt2)` that just create a rectangle transformed into a certain way, and `draw_point(vec2 pt, float_t radius)` which creates a dot.~~
    - ahhhh, but im not confident that it's the best idea to have those ui drawing functions.
        - unreal has canvases you make and then they just appear. i kinda like that. it's different from unity bc it doesn't rly exist in the real world but hey it's nice.
    - okay, so having a level loading json scheme kinda like for .btscene files would be good! just have names be keys i think (bc i wanna be able to search via keys). So access it like:
    ```cpp
    TXP::UI_state ui_state;

    // Add event to "jojo.btui"'s "btn_play_game" button.
    // @NOTE: this works even if the canvas is not loaded, so generally adding events would be
    //        something done in the beginning.
    // @NOTE: events only trigger if the canvas is loaded and it is the front-most
    //        canvas (`load_idx == 0`).
    ui_state.canvas("jojo.btui").elem("btn_play_game").add_event(UI_EV_ON_LMB_PRESS, []() {
        // Do stuff...
    });

    // Invalidates UI state for the button so that an animation can play.
    // @NOTE: if the canvas isn't loaded (so the elem doesn't exist) then this call is ignored
    //        and a warning message is printed.
    ui_state.canvas("jojo.btui").elem("btn_play_game").set_width(123.0f);

    // Loads a canvas onto the canvas stack (0 is the top-most/front-most).
    // @NOTE: this errors if already loaded.
    // @NOTE: loading isn't immediate (happens during the `ui_state.tick()` call).
    ui_state.load_canvas_to_front("jojo.btui");

    ui_state.unload_front_canvas();

    // Loads a canvas outside the canvas stack (is_loaded == true and load_idx == 0
    // and is_persistent == true).
    ui_state.load_persistent_canvas("persistent_stuff.btui");

    ui_state.unload_persistent_canvas("persistent_stuff.btui");

    // Do stuff when a canvas is loaded.
    if (ui_state.canvas("jojo.btui").is_loaded)
    {
        // Do stuff...
    }

    // Do stuff when a canvas is loaded and in the front.
    // Hmmm, hopefully the implementer will know in her head which canvas is supposed to be
    // persistent and stuff without needing the `is_persistent` flag. But it's there in case
    // (and also to throw an error for using the wrong function).
    if (ui_state.canvas("jojo.btui").is_loaded &&
        ui_state.canvas("jojo.btui").load_idx == 0)
    {
        // Do stuff...
    }

    // This must be called once per frame (probably after all the ui_state changes, and
    // right before ui_state draws).
    ui_state.tick();
    ```
    - THOUGHT: yknow, it feels like there are shaders and then there are materials. i rly need to figure out how to organize the two. or maybe the render-object getting organized into the render lists is something that needs to happen in its own step instead of being inside the shader code (like the allocate function).
        - idk, it just feels like it needs some kind of reorg eventually.
    - [x] get the thingies drawing.
    - [x] create compute shader to write 

- [x] camera system for locking onto enemy.
    - [x] create camera framing debug images depending on player char mode.
        - [x] for regular platforming, have player midsection be on bottom 1/3rd line with top of head around the 1/2 mark.
        - [x] for lock-onto-enemy, have player midsection be on bottom 1/3rd line and enemy be on top 1/3rd line.
    - [x] use more sophisticated positioning (see above).
        - ![try this](./targeting_cam_idea.png)
            - this did not work. didnt scale
        - tried this: https://www.desmos.com/calculator/zoqeoflnbx
            - w/ ![this image](./targeting_cam_framing_angle_idea.png)
            - i couldnt find the inverse!!
        - this one worked: ![this worked](./targeting_cam_angle_idea2.png)
            - basically used circle inscribing theorem to ensure that angle was correct.
            - [x] implemented, and it works, except for some distortion from the perspective matrix
        - [x] fix the backwards angle from getting too close
    - [x] there probably should be an orbit angle limit while grounded.
        - just made the angle be limited if y values of the target and the player are similar.

- [x] simple ui adding for the target reticle

- [x] reimplement attack animations
    - [x] do the stupid one
    - ok so there's an issue. the `character_movement.h` anim states sucks ass. there needs to be a way to know what state sets to create if an event (joystick tilted, jump btn pressed, )
    - so then, maybe the jump queue list needs some kind of input event to watch for (or just generic event, since CPUs don't listen for input events), and if it hears that event, then switches to another state set instead of emplacing one.
        - but then how do state sets work for something like a random set?
        - there should be the option to transition to a random set of state sets. for something like the player character, it could be transitioning to "st_jump" or "st_jump_mirrored" or something randomly. weights could be applied here too to affect the randomness.
        - and then for a CPU, it could be the list of available attacks to do.

    - hmmm, so the jump and the land are rough (landing goes to idle anim, then running anim)
        - [x] fixed the one-two with the landing going to idle anim then one tick later going to running anim instead of straight to running anim
        - i think the one frame lag of is_grounded is fine, but i think the jump start needs to come from the animation as an event

    - [x] got the jump up event put into the jump anim
        - needed to put the is_grounded detection event queue 2 ticks after the jump_up event instead of 1 tick after since the 1 tick delay for reeves getting executed.
        - [x] disable is_grounded for the one tick that jump_up reeve is happening (so 1 tick delay is swept under the rug essentially)

- [x] AFA editor really needs two features
    - [x] multi-select so i can drag multiple things at once
        - click and drag a rectangle for this???
            - i skipped it. only shift click. if rectangle is important, then do it but it doesn't seem worth atm
    - [x] copy paste for regions

- [x] BUGFIX: resizing main view kills ui image.
    - turns out the image needed to get rerendered.

- [x] BUGFIX: afa editor capsules and runtime data not updating.

- [x] reimplement guard animations
    - [x] initial did it.
    - ok, so i think the first frame of a non-state-set-change state transition also needs to get run for any possible afa stuff too. it's weird with the guard animations.
    - hmmm, why is this not a thing with st_idle and st_running??
        - [x] fix this.
    - when going up into a guard anim while running and locked onto a target:
        - [ ] ~~inherited velocity should not be the default state but the actual blended velocity.~~
            - solved by just not using ready_parry_from_running anim
        - [ ] ~~facing direction should be the direction the character changes to, not the velocity direction.~~
            - seems to just be an issue even with locking on and then jumping around. the facing direction is just inherited in a weird way?
                - fix this sometime later
            - solved it by just not letting input-based mvt be enabled in ready_parry anim

- [x] check that attack broadcast system works

- [x] get enemy doing attacks
    - [x] misc: have afa editor copy and paste independent of hovering over empty space (don't require the Shift+A tooltip to appear first).
    - enemy won't really need to pick a movement direction, but rather just keep trying to move towards player
        - as far as tilting, there's an assumption that the player character is a certain height.
        - so really it's just the player that needs to do the tilting.
        - enemy's midair tilting can be done w tilting the whole model so that shouldn't be that much of an issue.

        - so how about jumping forward? the animation should probably be 1m forward (at whatever speed wanted) and then something to override the root motion multiplier to what the distance to cover. probably a bool?
            - ahh, but the multiplier needs to get set once, so an event that calculates the distance needed to cover needs to be triggered, and then a region with a bool to use that calculated root motion multiplier.
                - [ ] do it.
                    - currently wip

    - this is tough, trying to figure out what design decisions to make

    - [x] animation for jump back and catch breath a bit.
        - [x] jump back
        - [x] side-to-side mvt for yousumi
        - [x] charge forward 1m, but with that root motion multiplier honing in
            - decided to make the jump 10m, so i think that'll be the standard.
        - [x] a regular, close attack combo
            - i'll just use the already made attack anim

    - [x] make the actual attacking and moving happen.
        - pressure. if pc does X to mob, then it's Y pressure:
            - attacks: 3
            - parry: ??
            - rushes up: 2
            - stands still in-range: 1
            - stands still out-range: 0
            - backs away: -1
            - consume consumable (e.g. heal): 1 (or could be a special case?)
        - maybe, just broadcasting the actions the characters are doing is what's needed? for "rushes up" that could be just getting closer to the enemy, or just a repeated calc that happens during the running anim (maybe just every footstep?).
            - when playing KUSR, walking/running around the enemy didnt have an effect, but doing a forward dodge had an effect.
            - also, being too far seems to cause an effect but also maybe not?

        - ok, so after playing a bunch of KUSR, it seems like it's just really down to a handful of things:
            - what distance away oppo is
            - whether oppo is currently healing
            - whether oppo is attacking or going to attack (sprint forward into super close range, or possibly jumping too?)
        - and then there's of course the pre-scripted things like the first action to happen during a phase etc.

        - basically when there is an action from oppo, then read it and process it using the `Detectable_character::Runtime_state` component.

        - [x] basic system like thingy is up and running i think????
        - [x] get the animations/animators/afas to cooperate.
            - [x] got basic structure and evq's filled in
            - [x] actual anims
                - make sure to add the `request_new_attack` thing!!
        - [x] step back 1m when doing zoom up.
            - ok ya that makes it feel soooo much better.

        - [x] add randomization to which attacks get used.
            - mmm having some kind of attack map or smth??
            - i was gonna use the arg for something, but idk how it'll be.
            - maybe the resulting state-set transition should be "ACTION_MAP_attacks" and "ACTION_MAP_movements" as a pre-determined value that can be used as a state set name, and arg will be used as the idx of that map.

- [x] add play sfx afa func

- [x] get parry anims to do stuff.
    - have there be the knockback inherited from `attack_send_root_motion_multi` (both same value for hurt and parry and block (this helps to line up the attack combo))
        - this is same for KUSR

- [x] add sfx to the attacks and stuff
    - yeah... umm, this really needs to get more readable and not stupid immediate.

- [x] shut down audioengine without popping
    - ok ig popping isn't dangerous but it doesn't sound pleasant.
    - it's _better_ but not good. im setting a deadline so i dont forget.
- [x] INCOMPLETE: adds positional audio
    - needed right hand coordinates for audio engine huh.
- [x] INCOMPLETE: position audio at correct position of entity and at correct bone too.
    - it's done, but there needs to be a better editor tool (like for the hitcapsule placement too)
- [x] INCOMPLETE: unloads audio once no channels are using a sound inside `update()`
    - maybe do the unload after a sound isn't getting used for 10 seconds (it would be a pain if a music track got unloaded heh).
    - does unload check every 1024 ticks


## Part 2

> it feels like the next goal is making a real enemy with a few attacks and a real fight w health and posture.

- [x] make some gfx improvements
    XXXXXXXXX - [ ] more materials
    XXXXXXXXX - [ ] texture converter to ktx2
    XXXXXXXXX - [ ] DECISION: uber shader or multiple different shaders?
    XXXXXXXXX     - good to think about at least, since making a material editor or at least viewer would be good... well that could just be a museum huh
    XXXXXXXXX     - maybe a script to gather and display everything in a gym could be good? like if something's a prefab type of thing
    XXXXXXXXX         - material orbs
    XXXXXXXXX         - prefabs
    XXXXXXXXX         - particle sims (also would be prefabs but hey)
    XXXXXXXXX         - decals??
    XXXXXXXXX     - for displaying all ui test stuff, there should be a debug menu in the pause menu
    - [x] ok so for now, just make these materials:
        - player body
        - ~~enemy body~~
        - ~~sword~~
        - ground
    - [x] make sure that the diffuse and specular in the shader are correct.
        - [x] or just make a pbr shader real quick?

- [x] BUGFIX: pbr isn't getting drawn correctly??
    - specular highlights show up on underside instead of overside
        - i think it's fixed??? would need ibl to double check ig.
        - [x] nope, need to do `cam_pos - world_pos` for the proper `V`
    - normal maps are weird af (better but the perturbance is not good enough??)
        - idk what im doing rly
        - disabled normal maps for now.
        - maybe once the specular highlights are fixed then normal maps will be fixed too???
        - [x] fixed! turns out it was bc they were imported as srgb instead of linear (compile_textures.py didnt convert to linear until a transfer func was assigned to the texture)

- [x] give player character attack combo
    - if press/release lmb a bunch of times type of thing.
    - [x] make rough charge/release anims
    - [x] add feature in afa editor to be able to play anim at 60fps looping
    - [x] add feature in afa editor to focus on root bone with camera
    - [x] ok now there needs to be a grid that shows how much character has moved in afa editor.
        - dang, wish it were transpraent ngl but oh well
    - [x] move main camera sound position to where the main scene camera is
        - while the afa editor is open, should just move the main cam to wherever the first afa editor cam is.
    - [x] make anims more smooth
        - the timing feels responsive, but it's discontinuous at the end of the 3rd move looping back into the 1st move.
        - the 3rd atk release is meant to stretch a bit longer, with 1st and 2nd being shorter.
        - eventually want it to be a 5 move, with 1 2 3- 4 5-
    - [x] add sfx and hurtcapsules for anims
    - [x] add floor compass for showing where start of char mvt is in grid floor.

    - [x] add guard canceling to anims.
        - might be too generous but it's in!

- [x] RENDERER: vignette

- [x] BUGFIX: there's a lot of crashing happening w the sound system. is unloading sounds really that hard???
    - i think it loses the memory pointers to strings when `std::unordered_map` has to reallocate. so i changed them to c strings.
    - open this back up if it's still an issue?

- [x] made skeleton of some kind of main viewport cam view preview slideshow.
    - i was thinking of having it be a slideshow of a moodboard (probably super far away), what the player sees from each entrance, an overhead view or smth, various views the player will see in funnels etc.

- [REVISIT] improve enemy attacks w readability
    - give enemy 5 different attack combos
    - make sure it's readable to parry all of them
    - it seems like something needs to give in order to have certain moves. ~~maybe there needs to be a distance-correcting anim that plays before each attack? so then the state-set would look like: `st_dist_to_3m,st_attack_2`, and if "st_dist_to_3m" is already around 3m, then it will just cut straight to the next anim, but if not then it will move either forward or backward to that position.~~
        - so KUSR solves this by only rewarding the player by being aggressive. if player backs off, then enemy backs off too which causes enemy to "heal" posture.
        - so ig the enemy should have this logic:
            - have close range attacks, and far range attacks
            - if posture is low (healed), then enable doing pinch attacks to close distance w player. i.e., do a pinch attack immediately.
            - if posture is high (danger), then be a bit more passive/conservative with far range attacks. give maybe 1-2 idle moves before doing a pinch attack.
                - or do that posture healing move that some characters in KUSR do.
            - if player heals, do a pinch attack.
            - assume player has to be 1m away to attack themselves, so make that assumption if was hit by player's sword.
            > i think this works bc the player won't be able to win unless they aggressively participate in the battle. if you had infinite KUSR spirit emblems, then it would be possible to spam mortal blade or a ranged attack, but that would be not fun cheese.
            > hmmm, ig KUSR's dragon flash, which is a ranged attack. also, the umbrella has projected force on it. hmmm, and shuriken and kunai exist. ig ranged attacks are just something that is a limited resource.
    
    - [x] add a maximum allowed distance for a certain attack.
        - added an attack min-max range so that limits which attacks can happen in which area.
    
    - there needs to be a reliable way to keep track of the distance.
        - i think just having a weird little list of realtime printed values would be useful.
        - [x] make the thing (in renderer external ifc).
        - this makes it a lot easier to see how the ranges are being moved thru.

    - having the enemy push an attack onto the stack and play a faraway attack when the attack distance becomes close range is stupid
        - easy solution: just decrease the atk action expiration time to make attacks think more in realtime
        - refactory solution: have `arg` be a float from 0-1 and that will be stored inside for the event. then, when the actual thing happens, then it will figure out the correct attack.
            - mmmm this wouldn't work so well with knowing the distance to the target.
        - split the difference: inside of the `arg` record the distance to the target. Then, if the event gets accepted, use the distance calculation and generate a new random number from 0 to 1.
            - [x] do this (also make the attack request messages last for longer than the tempo attack messages)
    
    - ok to have a working relationship w player attacks, the parry block anim and the guard block anim both need to be extended, so they can parry cancel but can't rly attack cancel or move cancel.
        - ofc tune to your discretion
        - [x] do it
        - @NOTE: so it turns out there needs to be an attack debounce, and the quickest that enemies in KUSR attack is 360bpm (jinsuke saze and emma), or 10 ticks @60fps, so that will be the debounce limit.
            - but the anim has to finish the parry knockback before the debounce is over. so the knockback is 8 frames and then on the 10th you can get hit or parry again.
                - ig the nightjar ninjas w their spinning blades never seemed to actually attack faster than 360bpm.
                - [x] limit ready-parry anim to only being able to re-parry after 10 ticks.

    - QA them with this info:
        - [ ] has hurtcapsules for the attacks
        - [ ] sets sending root motion multiplier (maybe this should just be a part of the attack afa func thing)
        - [ ] accepts msg from player that player is attacking rn (when wanted)
        - [ ] cancels anim into hurt anim when hit, or just gets additive anim to get hurt which doesn't cancel anim (when wanted)
            - since additive anims arent a thing yet, there needs to be a separate func to read a hit as something to play the hurt sfx and drop health.
        - [ ] hurtcapsules don't appear closer than 10 ticks apart (emma's ashina cross is that fast)

    - [x] thing: have some attacks that take advantage of the camera tracking!!

    - playchar atk timing:
        - if trying to intercept playchar before another attack:
            - light atk anim hit: frame 5ish, start another light atk: frame 17
            - release another light atk: frame 10
            - light atk anim hit: frame 5ish
            - total: 12 + 10 + 5 = 27 frames of vulnerability

        - if lets playcar get in another attack:
            - light atk anim hit: frame 5ish, start another light atk: frame 17
            - release another light atk: frame 10
            - light atk anim hit: frame 5ish, enter parry: frame 10
            - total: 12 + 10 + 5 + 5 = 32 frames of vulnerability
    
    - [ ] have enemy attacks "answer" by adding to a quicker queue an attack when there's more pressure.
        - in parry anim there could be "early request attack" and that could cause an attack to get queued up quicker, and this event only comes up if there's a certain amount of pressure built up.
        - [x] initial
        - [x] have enemy also be able to parry the next attack after getting hurt w/ stunning
            > hurt w/ stunning is when the animation changes instead of it being just an additive anim.
            - for some reason it's only working sometimes???
            - even just coming up to attack isn't working???
            - the attack messages are getting broadcasted, but not accepted.
            - bug fixed: the angle diff calc was bad.
            - ok, i think i just fixed it, it'll just be that when cpu gets hurt the reaction for parrying happens sooner than playchar
        - [x] make the camera movement when targeting opponent better
            - turns out just increasing accel was it
        - [ ] get pressure logic
        - [x] make "st_attack_4" face playchar with head during hold moment so that position isn't lost

- [x] make camera not immediately track target
    - this is mostly for making tracking the enemy a little harder, but it also allows for more aesthetic
    - so for the accel speed, there's a signed x velocity to the target, but for decel, it needs to know it's coming in too hot at a certain distance
    - [x] wip implementation

- [x] RQ: add fps cap (default 120? can be changed in the toml)
    - just added vsync bc that was the easiest thing to do for this

- [x] add ui health and posture
    - umm i think i need a ui editor
        - [x] a start
        - [x] basic hierarchy view.
        - [x] selecting hierarchy elem shows properties window
        - [x] can change the texture of the ui elem
        - [x] set parent
            - make sure valid name
        - [x] set name
            - make sure no name collisions!
        - [x] save/discard
        - [x] fix opacity blending
            - copied imgui's style
        - [x] SIDE QUEST: make burden metrics in performance window
        - [x] create new node
        - [x] duplicate node
            - did it but it doesn't copy children over too
            - fully capable!
        - [x] delete node
            - did it but it doesn't delete children too
            - fully capable!
        - [x] reorder w/ up/down buttons
        - [x] order checker that automatically checks order and prompts to save as corrected order if open in this editor (must match hierarchy)
        - [x] also make sure there isn't a circular dependency bc that would be bad!!! (max depth 10000 or smth idk)
    - [x] make the ui thingies.

    - [x] ~~create event where character gets hurt~~
        - no it should be the actual hitcapsule parts that cause the thing to update the health data
        - [x] do it (well, the mocked version tbh)
    - [x] use an event to trigger processing the last-received attack
        - put it in afa
        - [x] make system that processes it
    - [x] create system where the health gets affected and updates to the UI.
        - have it look to see if the update flag is set, and update it!
            - or for now just update it every frame
        - [x] have there be a tag based system of what kind of ui should be displayed.

    - [x] move the impl struct for elements into an impl header instead of having dupe copies.

    - [x] send some posture damage when there's a perfect parry

    - [x] have posture break and health depletion anim events

- [x] text rendering for the UI
    - [x] some way of generating atlas for fonts
        - use msdf generator (compiled it for macos but can be done for windows too)
        - maybe in the future have a compiling tool for it??
    - [x] make shader for rendering sdf
        - just ubershadered the current sprite          shader!
    - [x] make unit square mesh for sprite shader
    - [x] make text mesh generators so that the text part of the font can get used
        - this allows me to just have font rendering be an extension of the sprite shader
        - i think for nineslicing a similar extension will have to be used.
    - have different modes for ui elment:
        - image
        - empty
            - this one's super important!!
        - text
    - default opacity to 1 and anchor to 0.5x0.5 and color tint to white!

- [x] death screen and "ninsatsu" screen
    - [x] make health deplete anim
    - [x] make posture break anim too bc why not
    - [x] make the actual ui screens
    - [x] create the deathblow anim
        - figured out how to get two anims running at the same time!!
    - [x] make afa entries for deathblow anims
    - [x] connect the deathblow anim to the activation
        - how to space out the two characters?
        - have cheat menu perhaps?
        - ~~enemy character should have activation distance where if ~~
        - no actually, it should be the deathblow giver (aka playchar) that should be looking for other enemies to deathblow.
            - for flat deathblow, should be within a certain height difference and facing direction vs direction to target similarity.
        - [x] gets anims playing
        - [x] align the anims
            - the alignment and facing dir seem to be getting set in debugger but why isn't it getting to the actual chars?
            - [x] figure out why this attempt doesn't work
                - [FIXED] so the correction direction is flipped
                - [TEMP_FIXED] the inner physics bodies were also colliding with each other. turning them off seems to be working for the moment
                    - (maybe just turn them off during just the deathblow animation?)
                - [UNKNOWN] it's not the object position offset (0, 0, 1) that should be where the other char is placed, but rather the root bone position offsets
                    - this happens to be a nice number (0, 0, 2), but it could be not a nice number in the future
                    - if there is delta movement that could be it?
                    - it is the first frame's anim root motion delta pos of the deathblow giver (possibly receiver could have this bug too?)
                        - so 0.322 offset. offsetting it fixed the offset bug
                    - ok so the root motion isn't getting applied for some reason???
                        - yes it's gone:
                            ```log
                            [info ](1075) ::   THEA ZM aZAMn: 0.000, 0.000, 0.000
                            [info ](1075) ::   DING DONG POOKIE: -0.000, 0.000, 0.322
                            [info ](1075) ::     SLIMP DOONG JIJI: 0.000, 0.000, 0.000  (magn: 0.000) (magn_dt: 0.000)
                            [info ](1079) ::   DING DONG POOKI2: -0.000, 0.000, 0.419
                            [info ](1079) ::     SLIMP DOONG JIJI: -10.810, 0.000, -22.696  (magn: 25.139) (magn_dt: 0.419)
                            [info ](1083) ::   DING DONG POOKI2: -0.000, 0.000, 0.419
                            [info ](1083) ::     SLIMP DOONG JIJI: -10.810, 0.000, -22.696  (magn: 25.139) (magn_dt: 0.419)
                            [info ](1087) ::   DING DONG POOKI2: -0.000, 0.000, 0.150
                            [info ](1087) ::     SLIMP DOONG JIJI: -3.867, 0.000, -8.119  (magn: 8.993) (magn_dt: 0.150)
                            ```
            - [x] fixed facing angle not updating
            - [ ] ~~delete CTRL_DATA_LABEL_align_self_to_deathblow_other_entity~~
            - [x] IDEA: just use the animator root bones as positioning, `using set_position()` and just allow velocity
                - it didn't fix it
            - [x] FIXED IT!!
                - it turns out that the animator for renderer time profile was rendering one frame ahead, and the renderer for simulation time profile was updating then ticking one frame ahead before anim root motion gets calculated, so root motion was also one frame ahead. fixing these issues fixes the bug.

        - [x] clean up all the debug code from trying to fix the bug of anims not matching up.
    - [x] deactivate the inner shape while doing deathblow (of both chars doing the deathblow).
        - turn back on `s_create_inner_body`
        - turns it off, but it's not as simple as setting innershape to nullptr
        - [x] try setting the collisionlayers so it doesn't collide w anything?
            - this works!!! there's now a `NO_COLLIDE` layer.
        - [x] at the end, turn back on the inner body for winner
        - [x] for loser, turn off physics completely (well, switch out to ragdoll but there is none)
        - hey, so there's no way to check this, so add a check for this in the future

    - [x] BUG: for some reason the deathblow receiver's phys obj isn't getting deleted actually??
        - the phys obj was getting created again. had to remove the phys obj settings and char con settings too

    - [x] CHECK: make sure that the inner body of the deathblow giver comes back after giving a deathblow

    - using "will to live" consumables (tier 1 is gotten from "assassin training", but tier 2 is from tutorial end boss (the doctor) and tier 3 is from extra quest from the doctor)
    - you refill thru resting ofc, but how else do you reclaim "will to live"?? killing ppl isn't really the best thing, but it would match the sekiro way.
    - no actually! tier 2 and tier 1 are both from the doctor.

    - [x] update existing ui systems to new ui interface way
        - now it's rly easy for the boss oppo health to just disappear when they die

    - [x] add in ninsatu ui screen
        - [x] add "enemy_drops" section in enemy prefab. add "ninsatu screen" as a drop for the ui screen anim to show up, and then after that other things show up ig
            - it's at `component::Game_interrupt_event_queue::Interrupt_event`

    - [x] add in you died ui screen
        - use "will to live" consumables here.
        - resurrect video example in kusr: https://youtu.be/GrJXcNRIPxk?t=3978
        - for now, just going to leave it as able to infinitely resurrect

- [x] BUGFIX: turns out that `inherit_prev_velocity` reeve wasn't needed now that the root motion and one-frame-ahead combo bug was fixed!!

- [x] NEED: console view inside of engine
    - just have a giant paged char buffer and encode stuff yknow
    - [x] basic
    - [x] scroll to bottom
    - [x] filter by text
    - [x] filter by type
    - [x] clear console
    - [x] BUG: during simulation mode, eventually the console will poop its pants? freezes
    - [x] BUG: if log loops around, the head-tail is messed up
        - i would like to have old logs not disappear
            - this is kinda impossible
        - uses uint64 and use boundary char to separate log entries and modulo stuff

- [x] MAYBE BUT WANT: pull up console with a keyboard shortcut
    - maybe have this be its own dockspace rather than the console itself?
    - or have the console be assigned this dockspace permanently but other things can be dragged into that dockspace?
    - [x] got basic working
    - i do think that having another dockspace would be really good. how tho?
        - i ended up just doing an overlay dockspace that shwoops in from the bottom
    - shortcut is: ctrl + `

- [x] finish prev task: death screen and "ninsatsu" screen

- [x] BUGFIX: the `last attack` seems to be one tick behind? if i guard against something then parry it next time it will posture break me
    - probably related to also not being able to get the dying event to trigger either?
    - so it looks like the btafa wasn't catching the event that posture was broken or health depleted.
    - also, there should rly be some kind of flag of how to handle the health depletion
        - player: just straight to dying
        - boss or miniboss (anything with the deathblow dots): do posture break
        - zako enemy: have last breath 1-3sec window where can get deathblown, but if missed will just die
        - [x] done'd
- [x] BUGFIX: anim root motion multiplier/speed is bad after player is posture broken
    - ok it still be happening
    - for some reason at the end of the posture break anim, the root motion multiplier is written back to be 2
        - it's when enemy attacks playchar again while posture broken  //< this is root cause i think
    - i think the root cause's solution is to store the sent root motion and then have a separate afa that receives the sent root motion value
        - i think it might just be best to have it be its own function in the afa so that no systems have to pick up the afa and write stuff in
        - [x] do it
    - [x] fix deathblow receive anim not playing (just make sure that the deathblow anim event queue watch is 2 frames after can_deathblow is on)
- [x] FEATURE: have posture recover over time (except when attacking), and holding up guard speeds up recovery

- [x] in level editor view, have scene and main viewport camera sync if a checkbox is checked.
    - and have this checkbox checked by default
    - [x] get the capsule collider actually looking correct (two cap models and a hollow cylinder model)
    - [x] save/load the editor camera transform from last time the game was opened
        - [x] have each camera be one entry in the settings toml
        - [x] capture the camera orientations into the app settings
        - [x] load in the cam orientations

- [x] add clouds for renderer
    - ig I REALLY WANT CLOUDS but also it would be good to incorporate a simple algorithm now so that there's a baseline system that can be integrated into the renderer as other things are made
    - see here for more details: https://discord.com/channels/1563075165473083402/1565873391360155648
    - [x] create 256x256x32 texture for voxel grid (uncompressed for now)
        - have the voxel size be either 8 (to make 2km x 2km x 0.25 km) or 16 for twice the size (tho it may be a bit too grand???)
        - idk if i could even create a world that's going to fill the 2km squared space (^-^;)
        - the fortnite island is essentially 1km squared (for just the land), so i think it would be beyond my ambitions to try to make something bigger
        - hyrule in totk is around 8km squared, and that's due to it being mostly procgen'd. (ref: https://www.reddit.com/r/zelda/comments/1kfkz77/totk_revisiting_hyrule_death_mountains_height_and/)
    - [x] create simple dummy shader that gets ray marching started.
        - sooo many validation errors wtf!!
    - [ ] ~~create half res depth image with MAX filter using compute shader~~
        - perhaps look at amd single pass downfilter?
        - defer this to the future when occlusion culling is getting created and stuff too!
    - [x] simple green grinch transmittance fluffy ball out of the voxels
    - [x] delete commented out code in clouds shader .h/.cpp

- [x] BUG: for some reason renderer updates slower when changing the timescale?
    - i think it's not actually running at 120fps if this is the case. investigate it
    - it turns out the `interp_t` wasn't getting calculated correctly (was supposed to be multi instead of divide).

- [x] IMPROVE: make serialization/deserialization for settings.cpp's toml easier/better (write helper funcs)
- [x] IMPROVE: move the mutable parts of the `Health_stats_data` component to the runtime-state
    - [x] fix parrys not resetting the posture regen timer
- [x] IMPROVE: for all ecs `.remove()` calls, check to make sure that the 1 elem gets removed using some kind of thingy that emits a warning if not everything is removed.
    - having a macro helper in btlogger would be nice
- [x] IMPROVE: make the characters be one entity so that there's no "find the affecting entity"-like components
    - this is a bigger refactor.
    - this also will require a way to change the facing direction of just the render model and not the transform
- [x] IMPROVE: unify the way to tell if a character is the playchar. here are a couple ways:
    - `health_stats_data.ui_name == "playchar"`
    - `mvt_state_mode_t::MODE_PLAYER_CHAR`
    - the entity unifying task could solve this too (the IMPROVE before this)
        - ok, DECISION: only use `mvt_state_mode_t::MODE_PLAYER_CHAR`. also made a helper func `.is_player_char_mode()`

- [x] finish "improve enemy attacks w readability"
    - pressure response algorithm
        - a half-baked one is in, but it could be improved
        - ~~have the enemy add more pressure if it sees~~ ok maybe it should just be event based??
            - have an event for:
                - when entering the aggression radius (guarantee an attack)
                - when sprinting towards oppo
                - when attack
                - when heal
            - [x] change the early attack request to be just a solid timer
                - have there be a time buildup threshold and for sample enemy have it be one sec below the threshold
                    - so that the second time the timer comes in the 
            - [x] add to the timer more than the threshold for entering aggression radius
            > there's no sprinting or healing yet so defer those.
    - ~~more attack anims~~
        - defer

- [x] IMPROVE: fix the shader text mesh deletion code

- [x] BUG: fix last voxel traversal overstepping limit 

- [x] add sweep attacks and thrust attacks
    - hell yeah mikiri
    - jump goomba stomp

    - [x] PREREQUISITE: do these SOMEDAYs:
        - [x] SOMEDAY: create tool for easy placement of hitcapsules, hurtcapsules, and sfx emission.
            - add imguizmo to a random thing in afa editor
            - ok turns out i cant have two gizmos on at the same time
            - [x] have some way to represent a bone and vertex in an afa arg
                - string 
            - [x] migrate afa file to the new way w `bone_vec3`
            - [x] basic vec3 editing
            - [x] have bone transform-based editing
            - [x] make it so that leaving the 2nd bone name blank wont inherit the 1st bone name
                - remove any mention of it in the docs too

        - [x] SOMEDAY: change the hitbox to one single hitcapsule group.
            - actually no. it should be two, so that the legs can get masked away during a jump
            - [x] mask away the legs during jump and fall
        - [x] SOMEDAY: change the hurtboxes to an afa function region instead of a hitcapsule group that gets enabled/disabled.
            - the dynamic hurtcapsule should have:
                - the damage to deal
                - the knockback multiplier
                - what kind of parry opponent should do (parry-left, parry-right, or parry-strong)
                - whether perilous attack
        
        - [x] BUG: when pressing discard changes in AFA editor, it looks like there are uninitialized hitcapsules???
            - it probably needs a flush or smth when that happens
        - [x] BUG: fix being able to leave while afa is dirty and while command modal is open
            - leaving while modal is open is fine if its just not open when reloading (just make it part of editor state struct)
            - [x] fixed modal staying open when reopening afa editor

    - [x] DETOUR: i wanna just make some point lights in the engine for fun
        - it looks like point lights will have to be on its own buffer, since the numerous amounts of point lights cannot be in a vertex output/fragment input.
        - [x] POC for one point light success!
        - [x] move lighting information out of environment data buffer/struct
        - [x] create lighting information struct and buffer
        - [x] update cpp shader containers to use the new buffer
        - [x] yay it works!
        - in the future there would be a lighting manager that would gather all the visible light sources and include them in the render
        - [x] only show dir light in scene view (enshittification lol)

    - @NOTE: to create a sweep attack or mikiri attack, use the chkboxes in AFA editor, and then add in watches for the event queues for unguardable, unparryable, and mikiriable attacks in guard, dodge, parry anims (AND make sure they're higher priority than the regular on_hurt event)

    - [x] DETOUR: add tracy profiling

    - [x] add perilous indicator
        - ~~there probably needs to be a new shader for this~~
        - [x] billboard thingy
        - [x] make activate on there being a perilous message.
    - [x] add one sweep attack anim
        - [x] make it in blender
        - [x] make afa stuff for it in engine
        - [x] add nonparryable attrib to afa
    - [x] FIX: reorg the afa regions to make it spaced out a bit more
    - [x] CRASHFIX: make hitcapsule group set component and health component be required to both have each other
    - [x] create stomp anim
        - [x] made in blender
        - [x] make afa stuff
            - [x] make on_jump input event happen every time spacebar is pressed even when grounded (ig that can give input buffering too!)
            - [x] make jump midair for attack happen only when the attack landed
    - [x] add dodge anim
        - 8 directions (or just 4 and blendtree it) to keep consistency when doing it on gamepad
        - hmmm just 4 should be fine. i think mikiri will be determined by facing dirs not whether dodge anim is facing forward or not
        - [x] make stub anims
        - [x] put in afa info
        - [x] connect this anim to char mvt
        - [x] BUG: when pressing just dodge the direction isnt forward
            - should this be required for all blend tree actions?
            - ok so it looks like it goes (0, 0, 1) globally
        - [x] when holding a direction, should go into sprinting (but for now just have everything go into idle)
    - [x] create mikiri give/receive anims
    - [x] add afa info to mikiri
    - [x] get sync spacing working
        - i feel like it should be where the last attack is
        - it seems to be working, but i suspect it's one frame off
    - [x] print the frame idx during the anim
        - it really is one frame off. is that an issue?
        - yes, bc then it could be off distance-wise
    - [x] remake the mikiri so that it uses a pre-setup step (st_hurt_mikiri)
        - ok this works perfect
    - [x] do cleanup
        - [x] fix regression where facing/distancing doesn't happen w mikiri
        - [x] fix another regression where pair anim doesn't play on deathblow
        - [x] uggghhh the code doesn't look good
    - [x] have receive mikiri receive posture damage
    - [ ] ~~have return parry posture damage set the timer~~
        - this is already done

- [x] BUG: can cmd+v paste in afa editor when nothing is on clipboard

- [x] add back in crouching as just an idle anim
    - have there be an event for if the get-up from crouching is successful. if not, then go back to crouch anim
- [x] add back in jump midair for if next to a wall
    - have afa function that triggers checking for raycast of wall stuff
    - have that check produce an event to do the jump up, and that event queue will be watched!

- [x] BUG: hitting the enemy char after they're dead makes the game crash

- [x] add light manager
    - one obj that can control directional light
    - one obj each for each point light
- [x] add shadows for pbr renderer
    - 2 close, realtime cascades, and more faraway static cascades that only update when the directional light changes (but update it one of the faraway static cascades at a time per frame).
        - so max 3 cascades (both realtime cascades and one static cascade if dir light changes) get updated on one frame
    - look into this tech: https://discord.com/channels/1563075165473083402/1564514891862114314
    - [ ] ~~add hotswappable shaders~~
    - [x] make compile_assets.py only compile changed things (use hash map for keeping track)
        - [x] done'd with shaders
            - undone so that polling check can happen.
        - [x] done'd with built-shader-copy-to-asset-dir step
        - hmmm, i feel uncomfy with shaders not being quite right e.g. if they import modules. maybe have the thing running in the background for building shaders?
        - [x] make compile_assets.py poll for changes infinitely
        - [x] add in polling so that if anything changed hash then it would trigger a full recompile
    - [ ] ~~add checks for if any cglm header guards were defined before including btglm.h~~
        - im just gonna skip this 😬
    - [x] give shadows pcf
        - ended up just doing a vogel disk sampling system to make it stochastic
        - a blur pass or temporal pass in the future would clean this up
- [x] only render things in shadow map if they are a shadow caster
- [x] BUG: clearcolor for shadow maps is bad if left alone
    - clears to float::max() now
- [x] capture gpu timing for whole frame
    - note: turns out on macos with kosmickrisp it's just impossible to measure perf of compute shaders
- [x] extend performance window to show gpu time
    - ooo pretty graphs!

- [x] make it so player can't stand on top of npc or cpu
    - stomp is still good tho!
    - [x] nit: adds a small 10 frame window where playchar can jump if press jump button before hit ground
    - [x] change rotation order to YXZ and derive euler angle extraction math func
    - [x] fix static physics objects not scaling
    - [ ] ~~create a bit of a gym to make sure that wall sliding is enabled~~
        - [ ] ~~add saving button for the scene~~
            - DEFERRED: decide how to make the level editor once finish design plans for world editor
        - hmm i want to have an "add gameobject" button too but i think that it needs to be a prefab-based system and maybe there's a prefab editor and then the values can get overridden in the actual .btscene file??
    - [x] mark other characters with something to show that it should be not standable. maybe use a bit flag in userdata uint64?
        - the userdata flag works. there needs to be something to slide off the character tho
    - [x] make char slide off unstandable areas
        - use the `ground_normal` var and really only work for if `ground_normal.y > 0`
        - had it for only if using mvt based input (as opposed to anim based input) but forgot that mvt based input doesn't necessarily mean being midair, so added it regardless of mvt type.
- [x] add checkbox in phys obj config to set if standable or not
    - sets in .btscene that the chars are unstandable
- [x] fill in different parry and hurt types
    - will need 2 action maps, one for getting hurt a certain way and another for parrying a certain way (guard will just be same awkward anim)
    - the action maps will have the same indexes as `enum class Atk_dir` since the `.action_idx` that comes in will be that number
    - make the stomp anim use its own Atk_dir so that the defender/receiver of the stomp will make the bonk sound and decrease its own health but less than a typical attack
    - do i want the different anims be the same thing as one anim but in a blendtree or smth or do i want the anims be separate so then the AFAs are copied over?
        - or is there a way to make an AFA variant or smth??
    - ok after sleeping on it, there should be AFA variants. Where you can add to it but not subtract. i want to avoid the blendtree as much as possible (since it adds 2x runtime cost for nothing)
        - after thinking about it, it seems pretty impossible to be able to subtract unless if there are ids attached or smth.
            - so for now or for ever, just make it not removable, only add
    - [x] when an error comes up, play a sound
    - [x] throw error if base state name is not a base state (i.e. cannot have a variant of a variant)
    - [x] show both states in AFA editor
        - show base state in faded out, unclickable regions, and then variant state is regular
    - [x] can you make the priority levels mix?
        - maybe having regions overlapping is an error??
        - i could make them mix by iterating thru the row idxs and then always sampling from base state and variant state every time (make sure base state has higher priority... but also they shouldn't be overlapping)
    - [x] add box selecting (click and drag select, with shift extending whats selected)
        - [x] implemented
        - [x] fix not being able to start select above the 0th row idx
    - i feel like id feel a lot more confident that the AFAs are bug free if there were some kind of static analysis
    - [x] make heavycenter and from-below parry AFAs
    - [x] make heavycenter, from-above, and from below hurt AFAs
        - [x] anims
            - [x] heavycenter (Hurt_receive_heavycenter)
            - [x] hitground, lie down facefirst, then get up (Hitground_lyingfacefirst_getup)
            - [x] from-above (Hurt_receive_above)
            - [x] from-below (Hurt_receive_below) (only transition to hitground anim when hit ground)
        - [x] put into AFA editor
        - [x] make AFAs
    - [x] BUG: on AFA region paste, do a sort
        - Just ended up printing errors for debug build... meh (it was a lot of work to do re sorting when some kind of change would happen)
        - wait, i could just do a sort when the afa editor would be dirtied.
        - did it! it wasn't too bad, but if you can figure out how to scrub the timeline without deselecting regions, youll crash the app
        - oh wait, you can have "play anim looped" turned on...
        - [x] fixed; just prevent animator from updating unless all regions are sorted
    - [x] increase speed of knockback for anims:
        - parry heavycenter
            - just a little bit!!!
            - [x] looks good now. maybe could be a little quicker but moving on
        - hurt heavycenter
            - [x] looks good, needs to be midair or something to show that hitground-lyingfacefirst-getup hasn't started yet
                - maybe hold a diff pos and then at the last 5 frames transition to facefirst pose?
                - [x] done
        - add a Hurt_guard_heavycenter
            - [x] done

- [ ] make 3d texture for atmospheric scattering (128x32x32) (ref: https://simoncoenen.com/images/blog/010_doom_eternal_study/image15.png)
    - have amortization over 32 frames (on frame 1 update the directional light direction and camera position)
        - should this be blended from prev next?
            - REPLY: nah
        - should camera position be quantized?
            - REPLY: im thinking that having set camera positions depending on the area (can just be just above the planet radius or if there's a space area have that) will be the way to go for "quantization"
                - but if a dynamic camera is great, then let's do that instead!
    - [x] generate atmospheric scattering 3d texture
    - [x] make debug view
        - [x] rename blit to copy in everywhere for the copy func
    - [ ] include this 3d texture into fog (not amortized!!)
        - 160x90x64 texture. should z be logarithmic? it could be a little hard to do a lookup on if so
            - or rly easy bc it's designed to be logarithmic??
            - either way, we do want more detail closer up (especially since the shadows will be higher quality)
            - it would be cool to have terrain shadows and then include them in this fog thing
        - [x] REFACTOR: make new system for managing image lifetimes
            - have an `Extent` type that either can be a multiplier (based off render viewport size * a multiplier) or a static size
                - if a multiplier, then have it watch a render view idx
            - if an image is a multiplier size, then automatically destroy and recreate when a resize happens
            - or if the render view gets destroyed, also destroy the images that use that render view
            - Q: should descriptors get automatically recreated when this happens too?
                - image views would automatically be recreated hmmm
                - ok so now that there's a simple interface, now i gotta think about the descriptors and the `ImGui_ImplVulkan_Add/RemoveTexture()` func calls
                - A: for now, i think these should be left alone but in the future another refactor pass should focus on how to handle descriptor recreation
            - [x] make interface for creating image that relies on render view extent times a multiplier
                - maybe replace this with the VkExtent2D/3D?
                - since a render view extent would be something like (1920, 1080, 1), then to make a half res 3d texture with 8 depth, it would be something like:
                    ```cpp
                    Extent3D{
                        .width = 0.5,
                        .height = 0.5,
                        .depth = 8,
                        .relative_to_render_view_size = true,
                    };
                    ```
            - [x] rename `get_evaluated_extent()` to `get_extent()`, and then rename `get_extent()` the original to `get_input_extent()` or something
            - [x] remove commented out code (esp. `XXX_image.teardown()`)
            - NOTE: confirmed `set_render_view_sizes()` happens before any `create_image()`!!!
            - [x] rename `initialize_image()` to `setup_image()` so it corresponds to `teardown_image()`
            - Q: so how do we get the references be not broken? (bc it turns out we can't hand out the whole object, we gotta hand out references)
                - `s_created_images` cannot be reallocated, but we could allocate a new page of memory?
                - using `std::list`. how bad is memory fragmentation tho? we could page these
                    - it really isn't that bad. most images are allocated one afte the other (offset 192), and a couple (probably clouds and others that are allocated in the shader file) were really off
                    - it would be good to allocate them all together... oh wait, not necessary actually, bc they are only iterated over when recreating the swapchain or tearing down.
                    - so is there a way to insert the std::list node at a specific spot??
                    - well no that would be weird and memory dangerous to have even more memory management than the os
                    - just keep using the profiler... if theres a problem fix it then
        - [x] REFACTOR: make new system for easily creating shaders
            - inheritence? different versions for compute vs gfx?
            - how are resources going to be passed back and forth?
                - i was hoping for renderer.cpp to be able to hold onto handles of different things that could just be a void pointer, but at least it feels like giving resources
                - then they could get properly transitioned from beginning to end of frame
            - should we just try to do as much of an abstraction as possible? like closer to bare metal
            - how should pipeline and descriptor set creation be streamlined?
            - add hot swapped pipelines??
            - [ ] ~~extract push constants from shader reflection~~  im too lazy to
                - if push constants in any other stage than vertex/compute, then throw exception
                - mmmm the most important part is creating the `VkPushConstantRange` so shader creation is streamlined.
                - but a template could at least confirm that the reflection push constants and cpu side struct for push constants are the same size
                    - do this
            - [ ] ~~for graphics shader, give an `Allocated_image` as something to extract format from~~  not needed since just needed the format
                - i was thinking using it to extract dimensions too but that isn't necessary bc of the dynamic state.
                - honestly just passing in the vkformat is enough for this; no need to pass in `Allocated_image`
            - [x] make a default pipeline and pipeline layout setup scheme, and shaders that deviate can edit a copy of that struct to make their special pipelines
                - one version for gfx
                - one version for compute?? (would that even be possible??)
                - pipeline differences:
                    - sprite:
                        - diff push consts
                        - only all_textures desc set
                        - diff vertex binding
                        - diff color attachment format
                        - remove depth check
                        - add blend attachment
                    - directional_light_shadow:
                        - diff push consts
                        - no desc sets (@TODO: remove the unused desc sets)
                        - diff color attachment format
                        - enable depth clamp
                    - debug_color_wireframe:
                        - diff push consts
                        - no desc sets
                        - add blend attachment
                        - specify polygon mode fill (but this is also default behavior too)
                    - debug_color_grad_line:
                        - diff push consts
                        - no desc sets
                        - diff vertex binding
                        - line topology
                        - disable backface culling (not necessary since already line primitive)
                    - basic_diffuse:
                        - diff push consts
                        - no desc sets

                > it feels like the only things that really need changing are push consts, which desc sets are included, vertex binding, and image formats. other things can be edited after the fact?
                > also, the images don't need to be provided, just the formats (depth format, hdr rgba format, hdr r format, sdr rgba format are the 4 types it seems like)

                - so here's the interface:
                ```cpp
                // Like shader_pbr.
                Pipeline_config my_pipeline =
                    Shader::make_pipeline_config(sizeof(My_custom_push_consts),
                        { g.shadow_atlas_texture_descriptor_layout,
                          g.all_textures_descriptor_layout },
                        Shader::default_vertex_description(),
                        FORMAT_HDR_RGBA,
                        FORMAT_DEPTH,
                        {
                            // optional settings here (default is always false!!!!)
                            .enable_blending = true,
                            .disable_depth_test = true,
                            .disable_depth_write = true,
                            .enable_depth_clamp = true,
                        });
                ```
            
            - [x] do this again but for compute shaders
                - pipeline differences: mmm they were all pretty much the same

            > in the future, i think having the compute shaders especially handle the dispatch, descriptor sets, and binding all in one func would be great. graphics pipelines would be way more complex tho!

        - [ ] ~~use depth image to march thru space~~
            - this is incorrect

        - [x] create 3d texture
            - did the propagated one too (since they're essentially ping pong buffers)
        - [x] create compute shader
            - D: just use half res depth buffer that's calculated from leftover slang shader (even though texture size is 1/12)
            - maybe i need to make the propagation shader first so that it's easier to see the result??

        - [x] use the LUT color values instead of a debug value

        - [ ] ~~fix the generated LUT not looking correct~~
            - it could just be bc of not having all the luts calculated?
            - leave it/give up for now

        - [x] add in not contributing fog when the sample position is in a shadow
            - it's subtle but once there is indoor/outdoor gi, exposure eyesight shifting, and tweaks/corrections to how the fog accumulates the atmospheric scattering, i think it will look great

    - [x] make propagated 3d texture fog
        - this is really simple, it just makes another 3d texture that propagates values down the depth
        - it's so that lookup of the fog values can just be grabbing the depth and doing a 3d index lookup
        - i believe this one is written correctly

    - [x] add propagated 3d fog texture into postprocessing
        - i think this is all correct now, but need to check the slices
    
    - [x] check the slices of 3d fog propagated texture
        - im thinking the depth could be extremely biased towards the super crushed direction

    - [ ] ~~draw last slice of 3d texture as skybox (use ndc quad after everything else is drawn onto the hdr color buffer to draw the 3d texture)~~
        - this needs to be done a different way, if even wanted??
    - [ ] measure performance (idk how you would for the compute shader but at least measure on windows)

- [x] require "--kaihatu" flag to open the application w the editor.
    - have application draw ldr image to swapchain instead of imgui if no "--kaihatu" flag
    - include imgui performance metrics in the corner with "--perf-metrics" flag (only available if no "--kaihatu")
        - ofc the screen is still drawn to swapchain with this too
    > this is mostly to test performance on the steam deck

    - you can add this to `.vscode/settings.json`:
    ```json
    "cmake.debugConfig": {
        "args": ["--kaihatu"]
    }
    ```
    - ok, looks like it renders at 4110x2560 ish (super-4k) bc of retina mode or smth when doing the fullscreen (or just copying straight to swapchain)

    - [x] run the following when starting up the game:
        ```cpp
        BT_TRACE("ENTER ORBIT CAM MODE");
        camera.set_controlling_camera(0);
        lock_cursor_fn(true);
        ```

    - [x] print out the performance metrics
        - do this once per second?
        - or have debug printf?
        - or include imgui?
        - answer: use imgui
    - [x] position it so that it's in the top right

- [x] DEADLINE: make there be an on-create and on-destroy events
    - on-create seems easy, like add a component that then gets processed in an on-create system
    - on-destroy ig could just be marked with the same thing, but doesn't get to do that right before getting destroyed?
        - but it does get the luxury of having all the components be already made
    - VERDICT: only make on-create. there's no reason to make on-destroy, and if there were then maybe it will be necessary eventually

- [x] make art diorama for train station
    > see here: https://discord.com/channels/1563075165473083402/1581876919844995193
    - [x] door single
    - [x] metal fence (a little under door height?)
    - [x] guardrail fence (1m?)
    - [x] 4 seat bench
    - [x] trash bin
    - [x] concrete base (looks like a keycap) (holds up lamp posts and support beams for the buildings)
    - [x] lamp post


- [ ] make collision mesh data
    - [ ] plan out area themes
        - is story needed at this point?
    - [ ] create first world's basic world terrain
        - similar to noclip's dark souls collision data
        - QUESTION: should the terrain be made in blender or in engine?
            - it would be easier w many more tools in blender
            - but it may be bad for the collision in engine as a static mesh collider
                - ok, so consulting google's ai it says that heightfields are lower on memory and constant lookup, but decimated static collision meshes are quicker at runtime but higher memory and slower cook time (bvh creation etc)
            - DECISION: do static meshes made in blender
        - DECISION: use meshshapes for everything specially in this grayboxing stage, then move to doing boxshapes when performance starts suffering (>=2ms)

        > here is just for grayboxing
        - [x] make drawing concepts of below:
        - [ ] ~~ladder up to station roof~~
            - instead, have apartment balcony, then train walking overpass to jump onto
        - [ ] train top to jump onto
        - [ ] opening between the trees to see a lit building (probably bridge view?)
        - [ ] jump off and roll onto abandoned train platform
        - [ ] climb up hill that opens up to the lit building as it crests and descends into it
        - [x] playground in front of building where kid's dad is keeping guard at
            - just made some playground props
        - [ ] building where bottom floor is open and it's just village leader
        - [ ] upper floors where people are in hiding, and the operation room
            - (if made it up to the top, playchar will massacre everybody but then collapse and die at the end of it all)

    - [ ] create building block architecture (e.g. arches, stone steps), and include those as placeable gameobjects


- [ ] create editor grids
    - [ ] make the option to have 0 timeout debug lines (so they delete every simulation loop tick)
        - would need to have a double buffer and then switch when done emplacing debug lines
        - and then there would need to be a deletion event at the start of the simulation loop
    - [ ] allow for grids to have a bend over time (just worry about Y axis rotation)
        - at the center of the grid will have a blue line instead of a gray line and that is supposed to represent the uniform line, where the length between cells is exactly 1m
        - so at that line would be the best place to have a fence or something that will be going along the line
- [ ] create prefab system
    - create entity that has certain properties and then it can get created as a kind of "preset"
    - ig it should just be named as "entity presets"
- [ ] object placement
    - [ ] using the grid, can press wasd + qe to move objects around and r to rotate objects in the y axis 45 degrees
    - [ ] create an array modifier with grid unit offsets and a count so that repeated objects can get created this way instead of having to individually place objects
- [ ] implement scene saving

- [ ] DESIGN: using what you learned about the station diorama, figure out what areas you want
    - [ ] make list of environments
    - [ ] decide whether deferred rendering or forward
        - it's probably gonna be deferred tbh

- [ ] add additive anim and AFA
    - have AFA for additive anim, and it just plays the anim on top with AFA on top, and when the additive anim ends, the AFA ends too
        - even if state set or state changes, the additive anim stays (so attach it to the animator itself)
    - if another additive anim comes in, it will immediately play, interrupting the currently playing additive anim (so if hp/posture changes happen have it be the first frame of the AFA)
    - to attach an additive anim, use `"watch_event_queue"` AFA func to watch an event queue, and then check the "additive animation" checkbox (when it's made) to additively add it
    - THOUGHT: track the last recorded hit from a hurtcapsule and use it so that the same hit wont happen twice
        - mmm but a spin attack would be nice. then, have a var override flag where allowing new additive anims is not allowed and during that region is the timing before another hurt will be registered

- [ ] make camera rig for deathblow anim and posture break
    - see https://discord.com/channels/1563075165473083402/1573471576991469759

- [ ] create projectile spawning
- [ ] some fun: energy ball enemy shoots and you have to parry it back to each other until one of you gets hit.

- [ ] fix sound playing on bones where the sound position updates to follow the bone every frame.
    - just update the sound positions in simulation ticks. that's where the bones and the audio engine update anyway.

- [ ] BUG: when changing audio output (plugging in/out headphones), FMOD or the app crashes

- @NOTE: for pathfinding, just have to set enemy facing direction to go to next node to go to. pathfinding would happen during the st_runnning anim until enemy is close enough to player to do an attack

- [ ] ahhh frick, there's another audio engine error that pops up sometimes in `_error_check()`
    - i think it's fixed now?? if it comes up again, spank me!
    - REOPENING!!!
    - ok so looking at the fmodL version of the library, it looks like the logs are showing that sounds are actually released, so maybe i dont need to actually do any releasing on my end?
    - [ ] try seeing if there's any audio related crashes anymore by 2026/11/01
        - REOPENING!!!
        - happened again T-T  at 2026/10/22. the errors are below:
        ```log
        [LOG] SystemI::createSoundInternal             : Create name='assets/audio/punch_1.wav', mode=0x00000211
        [LOG] SystemI::createSoundInternal             : Sample 0/0: name='(null)', format=2, channels=2, frequency=48000, lengthbytes=91036, lengthpcm=22759, pcmblocksize=0, loopstart=0, loopend=0, mode=0x00000000, channelmask=0x00000000, channelorder=0, peakvolume=0.000000.
        [LOG] SystemI::createSoundInternal             : Create name='assets/audio/bloody_1.wav', mode=0x00000211
        [LOG] SystemI::createSoundInternal             : Sample 0/0: name='(null)', format=2, channels=2, frequency=48000, lengthbytes=159172, lengthpcm=39793, pcmblocksize=0, loopstart=0, loopend=0, mode=0x00000000, channelmask=0x00000000, channelorder=0, peakvolume=0.000000.
        [LOG] SystemI::createSoundInternal             : Create name='assets/audio/bloody_2.wav', mode=0x00000211
        [LOG] SystemI::createSoundInternal             : Sample 0/0: name='(null)', format=2, channels=2, frequency=48000, lengthbytes=213028, lengthpcm=53257, pcmblocksize=0, loopstart=0, loopend=0, mode=0x00000000, channelmask=0x00000000, channelorder=0, peakvolume=0.000000.
        [LOG] SystemI::createSoundInternal             : Create name='assets/audio/blade_pullout.wav', mode=0x00000211
        [LOG] SystemI::createSoundInternal             : Sample 0/0: name='(null)', format=2, channels=2, frequency=48000, lengthbytes=78064, lengthpcm=19516, pcmblocksize=0, loopstart=0, loopend=0, mode=0x00000000, channelmask=0x00000000, channelorder=0, peakvolume=0.000000.
        [LOG] SystemI::createSoundInternal             : Create name='assets/audio/groan_1.wav', mode=0x00000211
        [LOG] SystemI::createSoundInternal             : Sample 0/0: name='(null)', format=2, channels=2, frequency=48000, lengthbytes=226484, lengthpcm=56621, pcmblocksize=0, loopstart=0, loopend=0, mode=0x00000000, channelmask=0x00000000, channelorder=0, peakvolume=0.000000.
        [info ](9484) :: destroy_dangling_child_entities() took 0.002 ms.
        [info ](9484) :: check_loaded_scenes_integrity() took 0.006 ms.
        [warn ](9485) :: Nothing is built wtf?!?!?      rail_line_rider_update()
        [LOG] SystemI::createSoundInternal             : Create name='assets/audio/jump_grunt.wav', mode=0x00000211
        [LOG] SystemI::createSoundInternal             : Sample 0/0: name='(null)', format=2, channels=2, frequency=48000, lengthbytes=30256, lengthpcm=7564, pcmblocksize=0, loopstart=0, loopend=0, mode=0x00000000, channelmask=0x00000000, channelorder=0, peakvolume=0.000000.
        [error](10047) :: FMOD :: /Users/thea/repos/BTZC_game_engine/src/audio_engine/audio_impl_fmod.cpp:58
                                An invalid object handle was used.
        Assertion failed: (false), function _error_check, file audio_impl_fmod.cpp, line 24.
        ```
        - maybe try doing a log when doing the play sound thing??

- [ ] BUG: moving the window to a different virtual desktop on macos crashes the program
    - mayeb it's actualy just when doing discord screenshare on the actual window?
    - `2026-11-09 14:41:09.814162-0800 btzc_game_engine[60953:3453272] [AppKit] Invalid view geometry: width is negative.`
    - possibly switch to sdl3? or write custom windowing for macos. or just fork glfw?
    - it appears to work just fine on macos 27??
    - no it will stilll happen occasionally instead of all the time

- [ ] add check that `maxDrawIndirectCount` is >=65535 (2^16-1) (that's the min for non-android gpus) ( NOTE: there are a couple compat/software vulkan drivers that have it set to 1, which is a no-go)
    - it's in case during porting this is checked and caught. also, in case there's a weird error msg


## Ideas

- have a form that's kind of like ryuuryuumai where time slows down and you face a dir and lmb click to zoom that direction to attack a certain enemy and the stamina to do it lasts a certain amount of time and hits (ie the faster you can do the skill the more hits you can get in)
    - mmm so maybe instead of time slowing down, you just keep building the moves as you keep pressing lmb until you make it to full strength but you lose the waza if you hesitate and dont keep the rhythm, but you are allowed to slash at the air. the enemy can also parry you so yeah. may not be that effective who knows


## SOMEDAY

- [ ] move to deferred renderer with creating own draw calls (gpu driven rendering)
    - A2R10G10B10_UNORM_PACK32 is supported 100.0% on vulkan >=1.3 (for viewspace normals)

- [ ] SOMEDAY: decouple the render and simulation loops and multithread it.
    - ensure simulation loop runs at 60hz always (use precise wait and implement precise thread sleep)
    - run render thread (at least windowing specific stuff)

- [ ] SOMEDAY: track down all memory `new`/`delete` allocations in the render loop and eliminate them

- [ ] SOMEDAY: move actual movement to after afa regions are processed to remove one-tick lag from certain things (like jump_up reeve, or just reeves in general i think)
    - well, it looks like it's not just reeves, it's just random stuff. ig the is_grounded event put in the event queue, but that's not quite this issue being pointed out.
    - well, just do an investigation at the very least.

- [ ] SOMEDAY: add afa checks, like how `can_receive_deathblow` must be 2 frames shorter than watch `evq_on_receive_deathblow`

- [ ] SOMEDAY: get the animator unit tested so that regressions like the one i had to spend 4 days on dont happen again

- [ ] SOMEDAY: revisit volumetric fog propagation, where transmittance-luma should be multiplied together and then luma-multiplied after the fact (since the simple addition doesn't quite look right??)

- [ ] SOMEDAY: get picking and the selected entity wireframe model back in.

- [ ] SOMEDAY: figure out abstractions for shader and material creation

- [ ] SOMEDAY: fix the "first-and-last frame average root motion" hack.
    - this will definitely come up when doing start and stop root motion animations.

- [ ] SOMEDAY: make logging output to a file.
    - also, have runtime-error exceptions not contain a message, but rather print out the error message so it's viewable in the logging file.
    - also having a crash handler would be great.

- [x] SOMEDAY: make helper lib to convert rvec3 to vec3 like this:
    ```cpp
    void btglm_rvec3_to_vec3(ivec3 const chunk_xyz, rvec3 const src, vec3 dest);
    void btglm_vec3_to_rvec3(ivec3 const chunk_xyz, vec3 const src, rvec3 dest);
    ```
    - uses chunk system to copy things over.

    - NOTE: did partial impl, but later if you decide to do world chunking, the partial impl should get you 90% of the way there.
        - [x] search to ensure "write_render_transforms.cpp" doesn't show up in any notes.
            - left an extra "investigate this" note in one place.
        - [x] figure out what to do with the physics related conversions.


## RENDERER PLAN

- kick off compute for:
    - shadow cascade(s) mesh culling
        - has a far cutoff, but no near cutoff since things can be behind the ortho camera for shadow maps
    - main view mesh culling
        - frustum and occlusion using prev frame's hi-z depth
    - ~~light clustering into froxels~~   <- if needed
- shadow(s) pass.
- z-prepass that includes `discard;` like cutouts and dithers.
- opaque pass that uses `depth_equal` and no `discard;`.
- skybox pass
- stencil z-prepass for transparent objects.
- copy and blur opaque image for frosted glass.
- transparent pass that uses opaque image copy and `depth_equal` with z-prepass.

- SSAO
- SSSR
- DoF
- [x] vignette
- exposure targeting depending on what you're looking at.
- [x] tonemapping

- indoor/outdoor
    > i liked how OoT remake did their indoor/outdoor stuff, so this is moreso based off observations from the game
    - have movable entities (e.g. playchar, a pot they're carrying, etc) have a regular shadow outdoors, but when the camera goes indoors, change to an indoor drop shadow
    - something like a lamp swinging or something will have a dynamic shadow, and certain things will be a part of that
        - it would be great if point lights and spot lights didn't intersect bc then dynamic objects could just have one shadow at a time
        - or it could just have a best fit shadow?
    > how the heck do you even design an art direction??? do you just have simple models and draw over them??