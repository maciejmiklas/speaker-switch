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
#include "Storage.h"

void Storage::saveIrSignals(uint32_t irSignal1, uint32_t irSignal2) {
    LOG_ST(F("%s STORE IR"), NAME);
    storeMagic();

    EEPROM.put(EEPROM_ADDR1_IR_SIGNAL1, irSignal1);
    EEPROM.put(EEPROM_ADDR2_IR_SIGNAL2, irSignal2);
}

bool Storage::loadIrSignals(uint32_t &irSignal1, uint32_t &irSignal2) {
    if (!magicCorrect()) {
        return false;
    }
    EEPROM.get(EEPROM_ADDR1_IR_SIGNAL1, irSignal1);
    EEPROM.get(EEPROM_ADDR2_IR_SIGNAL2, irSignal2);
    return true;
}


bool Storage::magicCorrect() {
    uint32_t magic;
    EEPROM.get(EEPROM_MAGIC_ADDR, magic);
    return magic == EEPROM_MAGIC;
}

bool Storage::loadBrightness(uint8_t &value) {
    if (!magicCorrect()) {
        return false;
    }
    EEPROM.get(EEPROM_ADDR3_BRIGHTNESS, value);
    return true;
}

void Storage::storeMagic() {
    uint32_t magic = EEPROM_MAGIC;
    EEPROM.put(EEPROM_MAGIC_ADDR, magic);
}

void Storage::saveBrightness(uint8_t &value) {
    LOG_ST(F("%s STORE BRIG"), NAME);
    storeMagic();

    EEPROM.put(EEPROM_ADDR3_BRIGHTNESS, value);
}
