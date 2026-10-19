#include "Arduino.h"
/*
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.
 * The ASF licenses this file to You under the Apache License, Version 2.0
 * (the "License"); you may not use this file except in compliance with
 * the License.  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef BUTTONS_H
#define BUTTONS_H

#include "ArdLog.h"
#include "EventBus.h"
#include "Device.h"
#include "Util.h"
#include "ButtonListener.h"

class Buttons : public Device {
public:
    Buttons(ButtonListener **listeners, uint8_t listenersCount);

    void setup() override; // from Device.h
    void onCycle() override; // from Device.h

private:
    static constexpr const char *NAME = "BT";
    static constexpr uint8_t MAX_LISTENERS = 4;
    uint32_t processMs;
    uint32_t repeatMs;
    uint8_t lastButton;
    uint8_t listenerCount;
    ButtonListener **btnListeners;

    static void setupButton(uint8_t pin);
    void readButtons();
    bool canProcess(uint8_t pin);
};

#endif  // BUTTONS_H
