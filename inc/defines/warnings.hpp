/**
 * @file
 *
 * Warning definitions
 */

#pragma once

namespace warnings {
    /**
     * @brief Enumeration for warning levels
     */
    enum class WarningLevel {
        None,
        Low,
        High,
        Critical
    };

    /**
     * @brief Enumeration for warnings
     */
    enum class Warning {
        Overflow,
        Rotary_Homing,
        Syringe_Homing,
        High_Temp,
        Low_Temp,
        Low_Battery
    };
}