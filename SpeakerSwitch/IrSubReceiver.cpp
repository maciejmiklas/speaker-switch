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
#include "IrSubReceiver.h"
#include <IRremote.hpp>

IrSubReceiver::IrSubReceiver(LcdDisplay *lcd,
                             SystemStateManager *ssm,
                             Storage *sto) : lcd(lcd),
                                             ssm(ssm),
                                             sto(sto),
                                             lastChangeMs(0),
                                             irSignal1(5689),
                                             irSignal2(7737),
                                             irLearnSignal1(0),
                                             irLearnSignal2(0),
                                             state(IrState::RECEIVING),
                                             subCambridge(false) {
}

void IrSubReceiver::onSpeakerToCambridge() {
    subCambridge = true;
}

void IrSubReceiver::onSpeakerToYamaha() {
    subCambridge = false;
}

void IrSubReceiver::onSubToCambridge() {
    subCambridge = true;
}

void IrSubReceiver::onSubToYamaha() {
    subCambridge = false;
}

void IrSubReceiver::learnNextCode() {
    uint32_t irin = IrReceiver.decodedIRData.decodedRawData;

    if (irLearnSignal1 == 0) {
        irLearnSignal1 = irin;
        printIrCode(0, irin);
    } else if (irLearnSignal2 == 0 && irin != irLearnSignal1) {
        irLearnSignal2 = irin;
        printIrCode(1, irin);
        delay(SHOW_IR_LEARN2_MS);
    }

    if (irLearnSignal1 != 0 && irLearnSignal2 != 0) {
        lcd->printLine(0, "IR LEARN SUCCESS");
        lcd->printLine(1, "PRESS OK TO SAVE");
        state = IrState::WAITING_FOR_SAVE;
    }
}

void IrSubReceiver::printIrCode(const uint8_t row, const uint32_t signal) const {
    LOG_IR(F("%s S%d:0x%lX"), NAME, row, (unsigned long)signal);
    char buf[17];
    snprintf(buf, sizeof(buf), "IR %d:0x%lX", (row + 1), (unsigned long) signal);
    lcd->printLine(row, buf);
}

void IrSubReceiver::onBtnCancel() {
    if (state == IrState::RECEIVING) {
        return;
    }

    if (irLearnSignal1 != 0) {
        irLearnSignal1 = 0;
        irLearnSignal2 = 0;
        lcd->printAborting();
    } else {
        lcd->printClosing();
    }

    exitMenu();
}

void IrSubReceiver::onBtnMenu() {
    if (state == IrState::SHOW_CODES) {
        exitMenu();
    }
}

void IrSubReceiver::onBtnOk() {
    if (state == IrState::RECEIVING) {
        return;
    }

    if (state == IrState::SHOW_CODES) {
        exitMenu();
        lcd->printClosing();
        return;
    }
    if (irLearnSignal1 == 0) {
        return;
    }
    irSignal1 = irLearnSignal1;
    irSignal2 = irLearnSignal2;

    irLearnSignal1 = 0;
    irLearnSignal2 = 0;

    lcd->printSaving();

    state = IrState::RECEIVING;
    ssm->changeState(SystemState::IDLE);

    sto->saveIrSignals(irSignal1, irSignal2);
}

void IrSubReceiver::exitMenu() {
    state = IrState::RECEIVING;
    ssm->changeState(SystemState::IDLE);
}

void IrSubReceiver::onLearn() {
    if (state != IrState::RECEIVING) {
        return;
    }
    ssm->changeState(SystemState::SUBMENU);

    irLearnSignal1 = 0;
    irLearnSignal2 = 0;
    state = IrState::LEARNING;


    lcd->printLine(0, "WAITING.....");
    lcd->printLine(1, "WAITING.....");
}

void IrSubReceiver::onShowCodes() {
    ssm->changeState(SystemState::SUBMENU);

    state = IrState::SHOW_CODES;
    printIrCode(0, irSignal1);
    printIrCode(1, irSignal2);
}

void IrSubReceiver::processIr() {
    if (util_ms() - lastChangeMs < IR_STATE_CHANGE_MS) {
        return;
    }

    lastChangeMs = util_ms();
    uint32_t irin = IrReceiver.decodedIRData.decodedRawData;
    IrReceiver.printIRResultShort(&Serial);
    LOG_IR(F("%s IN:0x%lX"), NAME, (unsigned long)irin);
    if (irin == irSignal1 || irin == irSignal2) {
        LOG_IR(F("%s CMD:0x%lX"), NAME, (unsigned long)irin);

        eb_fire(BusEvent::IR_SUB_CMD);

        subCambridge = !subCambridge;
        eb_fire(subCambridge ? BusEvent::SUB_TO_CAMBRIDGE : BusEvent::SUB_TO_YAMAHA);
    }
}

void IrSubReceiver::onCycle() {
    if (!IrReceiver.decode()) {
        return;
    }

    if (state == IrState::LEARNING) {
        learnNextCode();
    } else {
        processIr();
    }

    IrReceiver.resume();
}

void IrSubReceiver::setup() {
    IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

    // Load IR signals from EEPROM if valid
    if (sto->loadIrSignals(irSignal1, irSignal2)) {
        LOG_IR(F("%s Loaded IR codes: 0x%lX, 0x%lX"), NAME, (unsigned long)irSignal1, (unsigned long)irSignal2);
    }

    EB_REG(BusEvent::IR_SUB_LEARN, this, onLearn);
    EB_REG(BusEvent::IR_SUB_SHOW_CODES, this, onShowCodes);
    EB_REG(BusEvent::SPK_TO_YAMAHA, this, onSpeakerToYamaha);
    EB_REG(BusEvent::SPK_TO_CAMBRIDGE, this, onSpeakerToCambridge);
    EB_REG(BusEvent::SUB_TO_YAMAHA, this, onSubToYamaha);
    EB_REG(BusEvent::SUB_TO_CAMBRIDGE, this, onSubToCambridge);
}
