/**
 * @file
 *
 * Warning header
 */

#pragma once

#include <tuple>

#include "defines/warnings.hpp"
#include "defines/status.hpp"

namespace warnings {
    extern WarningLevel warning_level;
    extern Warning warning;

    void set_warning(WarningLevel new_warning_level, Warning new_warning);
    std::tuple<WarningLevel, Warning> get_warning(void);
}