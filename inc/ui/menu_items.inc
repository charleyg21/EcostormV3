Menu main_menu_settings = {
    .tag = 0,
    .line1 = "       SELECT       ",
    .line2 = "      Settings      ",
    .parent = nullptr,
    .child = nullptr,
    .up = nullptr,
    .down = nullptr,
    .callback = nullptr,
    };
    
        Menu settings_set_time = {
        .tag = 0,
        .line1 = "                    ",
        .line2 = "      Set Time      ",
        .parent = &main_menu_settings,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = edit_system_time,
        };
        main_menu_settings.child = &settings_set_time;
    
        Menu settings_dispense_time = {
        .tag = 0,
        .line1 = "                    ",
        .line2 = "    Dispense Time   ",
        .parent = &main_menu_settings,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = edit_dispense_time,
        };
    
        Menu settings_service_cycle = {
        .tag = 0,
        .line1 = "                    ",
        .line2 = "   Service Cycle    ",
        .parent = &main_menu_settings,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = edit_num_service_cycles,
        };
    
        Menu settings_num_of_rinses = {
        .tag = 0,
        .line1 = "                    ",
        .line2 = "    # of Rinses     ",
        .parent = &main_menu_settings,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = edit_num_rinses,
        };
    
        Menu settings_version = {
        .tag = 0,
        .line1 = "  Software Version  ",
        .line2 = VERSION_STRING,
        .parent = &main_menu_settings,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = nullptr,
        };
    
        Menu settings_exit = {
        .tag = 0,
        .line1 = "                    ",
        .line2 = "            EXIT?   ",
        .parent = &main_menu_settings,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = exit_menu,
        };
    
        settings_set_time.up = nullptr;
        settings_dispense_time.up = &settings_set_time;
        settings_service_cycle.up = &settings_dispense_time;
        settings_num_of_rinses.up = &settings_service_cycle;
        settings_version.up = &settings_num_of_rinses;
        settings_exit.up = &settings_version;
    
        settings_set_time.down = &settings_dispense_time;
        settings_dispense_time.down = &settings_service_cycle;
        settings_service_cycle.down = &settings_num_of_rinses;
        settings_num_of_rinses.down = &settings_version;
        settings_version.down = &settings_exit;
        settings_exit.down = nullptr;
    
    Menu main_menu_first_time = {
    .tag = 0,
    .line1 = "      MAIN MENU     ",
    .line2 = "      1st Time      ",
    .parent = nullptr,
    .child = nullptr,
    .up = nullptr,
    .down = nullptr,
    .callback = nullptr,
    };
    
        Menu first_time_purge_and_rinse = {
        .tag = 0,
        .line1 = "                    ",
        .line2 = "  Purge and rinse   ",
        .parent = &main_menu_first_time,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = prime,
        };
        main_menu_first_time.child = &first_time_purge_and_rinse;
    
        Menu first_time_exit = {
        .tag = 0,
        .line1 = "                    ",
        .line2 = "            EXIT?   ",
        .parent = &main_menu_first_time,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = exit_menu,
        };
    
        first_time_purge_and_rinse.up = nullptr;
        first_time_exit.up = &first_time_purge_and_rinse;
    
        first_time_purge_and_rinse.down = &first_time_exit;
        first_time_exit.down = nullptr;
    
    Menu main_menu_manual_mode = {
    .tag = 0,
    .line1 = "      MAIN MENU     ",
    .line2 = "     Manual Mode    ",
    .parent = nullptr,
    .child = nullptr,
    .up = nullptr,
    .down = nullptr,
    .callback = nullptr,
    };
    
        Menu manual_mode_rotary_valve_and_syringe = {
        .tag = 0,
        .line1 = "  Rotary Valve   ",
        .line2 = "  & Syringe      ",
        .parent = &main_menu_manual_mode,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = not_implemented,
        };
        main_menu_manual_mode.child = &manual_mode_rotary_valve_and_syringe;
    
        Menu manual_mode_flush = {
        .tag = 0,
        .line1 = "                 ",
        .line2 = "      Flush      ",
        .parent = &main_menu_manual_mode,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = not_implemented, //flush not implemented yet
        };
    
        Menu manual_mode_rehome = {
        .tag = 0,
        .line1 = "                 ",
        .line2 = "     Rehome      ",
        .parent = &main_menu_manual_mode,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = rehome,
        };
    
        Menu manual_mode_run_single_cycle = {
        .tag = 0,
        .line1 = "                 ",
        .line2 = " Run single cycle",
        .parent = &main_menu_manual_mode,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = cycle,
        };
    
        Menu manual_mode_run_nonstop = {
        .tag = 0,
        .line1 = "                 ",
        .line2 = "   Run nonstop   ",
        .parent = &main_menu_manual_mode,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = cycle_continuously,
        };
    
        Menu manual_mode_exit = {
        .tag = 0,
        .line1 = "                    ",
        .line2 = "            EXIT?   ",
        .parent = &main_menu_manual_mode,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = exit_menu,
        };
    
        manual_mode_rotary_valve_and_syringe.up = nullptr;
        manual_mode_flush.up = &manual_mode_rotary_valve_and_syringe;
        manual_mode_rehome.up = &manual_mode_flush;
        manual_mode_run_single_cycle.up = &manual_mode_rehome;
        manual_mode_run_nonstop.up = &manual_mode_run_single_cycle;
        manual_mode_exit.up = &manual_mode_run_nonstop;
    
        manual_mode_rotary_valve_and_syringe.down = &manual_mode_flush;
        manual_mode_flush.down = &manual_mode_rehome;
        manual_mode_rehome.down = &manual_mode_run_single_cycle;
        manual_mode_run_single_cycle.down = &manual_mode_run_nonstop;
        manual_mode_run_nonstop.down = &manual_mode_exit;
        manual_mode_exit.down = nullptr;
    
    Menu main_menu_alarms = {
    .tag = 0,
    .line1 = "      MAIN MENU     ",
    .line2 = "       Alarms       ",
    .parent = nullptr,
    .child = nullptr,
    .up = nullptr,
    .down = nullptr,
    .callback = nullptr,
    };
    
        Menu alarms_overheat = {
        .tag = 0,
        .line1 = "    Overheat     ",
        .line2 = "                 ",
        .parent = &main_menu_alarms,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = not_implemented,
        };
        main_menu_alarms.child = &alarms_overheat;
    
        Menu alarms_overflow = {
        .tag = 0,
        .line1 = "    Overflow     ",
        .line2 = "                 ",
        .parent = &main_menu_alarms,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = not_implemented,
        };
    
        Menu alarms_syringe_homing = {
        .tag = 0,
        .line1 = "Syringe - homing ",
        .line2 = "                 ",
        .parent = &main_menu_alarms,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = not_implemented,
        };
    
        Menu alarms_rotary_valve_homing = {
        .tag = 0,
        .line1 = "Rotary Vlv Homing",
        .line2 = "                 ",
        .parent = &main_menu_alarms,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = not_implemented,
        };
    
        Menu alarms_flush_valve = {
        .tag = 0,
        .line1 = "   Flush Valve   ",
        .line2 = "                 ",
        .parent = &main_menu_alarms,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = not_implemented,
        };
    
        Menu alarms_exit = {
        .tag = 0,
        .line1 = "                    ",
        .line2 = "            EXIT?   ",
        .parent = &main_menu_alarms,
        .child = nullptr,
        .up = nullptr,
        .down = nullptr,
        .callback = exit_menu,
        };
    
        alarms_overheat.up = nullptr;
        alarms_overflow.up = &alarms_overheat;
        alarms_syringe_homing.up = &alarms_overflow;
        alarms_rotary_valve_homing.up = &alarms_syringe_homing;
        alarms_flush_valve.up = &alarms_rotary_valve_homing;
        alarms_exit.up = &alarms_flush_valve;
    
        alarms_overheat.down = &alarms_overflow;
        alarms_overflow.down = &alarms_syringe_homing;
        alarms_syringe_homing.down = &alarms_rotary_valve_homing;
        alarms_rotary_valve_homing.down = &alarms_flush_valve;
        alarms_flush_valve.down = &alarms_exit;
        alarms_exit.down = nullptr;
    
    
    main_menu_first_time.up = nullptr;
    main_menu_settings.up = &main_menu_first_time;
    main_menu_manual_mode.up = &main_menu_settings;
    main_menu_alarms.up = &main_menu_manual_mode;
    
    main_menu_first_time.down = &main_menu_settings;
    main_menu_settings.down = &main_menu_manual_mode;
    main_menu_manual_mode.down = &main_menu_alarms;
    main_menu_alarms.down = nullptr;
    
    const Menu* main_menu = &main_menu_first_time;
