/*
 * Copyright © 2021 Jonathan Starr
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the “Software”), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */

/**
 * @file
 *
 * @author Jonathan Starr <jonstarr@utexas.edu>
 * @date April 2nd, 2021
 *
 * @brief Button filter helper class definition.
 */

#pragma once

#include "main.h"

#include "cmsis_os.h"

#include "stream_buffer.h"
#include "timers.h"

#include "helpers/cmsis_os.hpp"

namespace helpers {

/**
 * @brief Button filter class declaration.
 *
 * The button filter is simply a thread, timer, and state machine that
 * debounces buttons. It does this by listening to listening to events
 * registered through signal_change_event(). If a change occurs with no
 * subsequent change within debounce_ticks, the pin state is read and the
 * appropriate _on_press() or _on_release() callback is called.
 */
class ButtonFilter {
public:
    /**
     * @brief Instantiate the button filter helper object.
     * @param priority       CMSIS-OS priority to use for debounce thread.
     * @param debounce_ticks Number of delay ticks for debouncing.
     */
    explicit ButtonFilter(
        osPriority_t priority = osPriorityNormal, uint32_t debounce_ticks = 50)
        : _debounce_ticks(debounce_ticks)
        , _debounce_timer(_debounce_timer_callback, this)
    {
    }

    /**
     * @brief Initialize the button filter helper object.
     *
     * This initializes the encapsulated CMSIS-OS objects.
     */
    void init(void) { _debounce_timer.init(osTimerOnce); }

    /**
     * @brief Register a rising / falling event with the filter.
     */
    void signal_change_event_from_isr(void)
    {
        auto* const handle = static_cast<TimerHandle_t>(_debounce_timer.get_handle());

        if (xTimerChangePeriodFromISR(handle, _debounce_ticks, 0) != pdPASS) {
            return;
        }

        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        if (xTimerStartFromISR(handle, &xHigherPriorityTaskWoken) != pdPASS) {
            return;
        }

        switch (_state) {
        case PRESSED:
            _state = RELEASING;
            break;
        case RELEASED:
            _state = PRESSING;
            break;
        default:
            break;
        }

        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }

private:
    /**
     * @brief Callback to call when the button has been pressed.
     */
    virtual void _on_press(void) = 0;

    /**
     * @brief Callback to call when the button has been released.
     */
    virtual void _on_release(void) = 0;

    /**
     * @brief Helper method to determine if the button is in a "pressed" state.
     */
    virtual bool _button_pressed(void) = 0;

    enum ThreadFlag { BUTTON_CHANGED, UNKNOWN };
    static constexpr auto FLAGS = { ThreadFlag::BUTTON_CHANGED };

    // Number of ticks before the debounce timeout event.
    const uint32_t _debounce_ticks;

    // Encapsulate a static debounce timer object.
    cmsis_os::StaticTimer _debounce_timer;

    /// @brief Enumeration of the button state.
    enum State {
        PRESSED,
        PRESSING,
        RELEASED,
        RELEASING,
    } _state
        = RELEASED;

    /// @brief Callback called by helper thread on button change.
    void _on_change(void) { }

    /// @brief Helper method to determine if the button is in the "released" state.
    bool _button_released(void) { return not _button_pressed(); }

    /// @brief Callback called by timer when debounce ticks has occurred.
    static void _debounce_timer_callback(void* parameters)
    {
        auto button_filter = static_cast<ButtonFilter*>(parameters);
        button_filter->_on_debounce_timeout();
    }

    /// @brief Callback called by timer when debounce ticks has occurred.
    void _on_debounce_timeout(void)
    {
        const bool pressed = _button_pressed();
        if (pressed and _state == PRESSING) {
            _on_press();
        }

        const bool released = not pressed;
        if (released and _state == RELEASING) {
            _on_release();
        }

        _state = pressed ? PRESSED : RELEASED;
    }
};

} // namespace helpers
