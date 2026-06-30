
//
// Included Files
//
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "src/scicomm.h"
#include "math.h"

float a1 = -1.999733f;
float a2 = 1.0f;

float b0 = 24.97e-6f;
float b1 = -17.76e-9f;
float b2 = -24.99e-6f;

float kp = 40.0f;
float ki = 55850.0f;

// float theta = 0.0f;

// float amplitude = 13.0f;
// float fs = 20000.0f;     // 
// #define freq 60.0f     //
#define fsck 15e5f

#define PI 3.1415f
// #pragma DATA_SECTION(a1, a2, b0, b1, b2, kp, ki, "CpuToCla1MsgRAM");
// #pragma DATA_SECTION(AMP, "CpuToCla1MsgRAM");
// volatile float AMP;

#pragma DATA_SECTION(vg, "CpuToCla1MsgRAM");
float vg;

// #pragma DATA_SECTION(Iref, "CpuToCla1MsgRAM");
// float Iref;

#pragma DATA_SECTION(iL, "CpuToCla1MsgRAM");
float iL;

#pragma DATA_SECTION(u, "Cla1ToCpuMsgRAM");
float u;

#pragma DATA_SECTION(fVal,"CpuToCla1MsgRAM");
float fVal;
#pragma DATA_SECTION(fResult,"Cla1ToCpuMsgRAM");
float fResult;

// #pragma DATA_SECTION(mudou_amp,"CpuToCla1MsgRAM");
// volatile bool mudou_amp = false;

// #pragma DATA_SECTION(ampli,"CpuToCla1MsgRAM");
// volatile float ampli = 13.0f;

void main(void)
{
    // AMP = 13.0f;
    Device_init();
    Interrupt_initModule();
    Interrupt_initVectorTable();
    Board_init();

    EINT;
    ERTM;

    for(;;)
    {
        if (SCI_getRxFIFOStatus(SCIO_BASE)>3)
        {

            protocolReceiveData(SCIO_BASE, &iL, sizeof(float));
            protocolReceiveData(SCIO_BASE, &vg, sizeof(float));
            CLA_forceTasks(myCLA0_BASE,CLA_TASKFLAG_1);
            protocolSendData(SCIO_BASE, &u, sizeof(float));
            // DEVICE_DELAY_US(100000);
        }
    }
}




__interrupt void cla1Isr1 ()
{
    // theta += 2.0f * PI * freq / fs;

    // if(theta >= 2.0f * PI)
    // {
    //     theta -= 2.0f * PI;
    // }

    // Iref = amplitude * sinf(theta);
    // ampli = 13.0f;
    fVal = fResult;
    Interrupt_clearACKGroup(INT_myCLA01_INTERRUPT_ACK_GROUP);
}
