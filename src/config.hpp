#pragma once

// Focus Motor Driver Configuration
#ifndef FOCUS_DRIVER_TYPE
    #define FOCUS_DRIVER_TYPE DRIVER_TYPE_TMC2209_UART
#endif
#ifndef FOCUS_DRIVER_CURRENT
    #define FOCUS_DRIVER_CURRENT 800  // in mA
#endif
#ifndef FOCUS_DRIVER_MICROSTEPS
    #define FOCUS_DRIVER_MICROSTEPS 4
#endif
#ifndef FOCUS_SILENT_MODE
    #define FOCUS_SILENT_MODE true
#endif
