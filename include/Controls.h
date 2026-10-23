#pragma once
#include <Arduino.h>
#include <vector>

#include "constants.h"
#include "GameLogic.h"



class Controls {
public:
    Controls(int clk, int dt, int sw)
        : pin_CLK(clk), pin_DT(dt), pin_SW(sw) {}

    void setup();
    void loop();

private: 
    const int pin_CLK;
    const int pin_DT;
    const int pin_SW;


    int encoder_position { 0 };
    int last_encoder_position { 0 };

    int last_CLK;
    int current_CLK;

private:
    static Controls* instance;
    static void encoderISR();

    void readEncoder();
};