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
#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>
#include <EEPROM.h>
#include "ArdLog.h"

class Storage {
public:
    void saveIrSignals(uint32_t irSignal1, uint32_t irSignal2);

    bool loadIrSignals(uint32_t &irSignal1, uint32_t &irSignal2);

    void saveBrightness(uint8_t &value);

    bool loadBrightness(uint8_t &value);

private:
    static constexpr const char *NAME = "ST";
    static constexpr uint8_t EEPROM_MAGIC_ADDR = 0;
    static constexpr uint32_t EEPROM_MAGIC = 0xDEADBEEF;
    static constexpr uint8_t EEPROM_ADDR1_IR_SIGNAL1 = 4;
    static constexpr uint8_t EEPROM_ADDR2_IR_SIGNAL2 = 8;
    static constexpr uint8_t EEPROM_ADDR3_BRIGHTNESS = 12;

    bool magicCorrect();
    void storeMagic();
};

#endif  // STORAGE_H
