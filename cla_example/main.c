//
// Included Files
//
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "src/scicomm.h"
#include "math.h"

// Tensão da rede
#pragma DATA_SECTION(vg, "CpuToCla1MsgRAM");
float vg;

// Corrente 
#pragma DATA_SECTION(iL, "CpuToCla1MsgRAM");
float iL;

// Ação de controle
#pragma DATA_SECTION(u, "Cla1ToCpuMsgRAM");
float u;

void main(void)
{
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
            protocolReceiveData(SCIO_BASE, &iL, sizeof(float)); // Ler corrente do PLECS
            protocolReceiveData(SCIO_BASE, &vg, sizeof(float)); // Ler tensão do PLECS
            CLA_forceTasks(myCLA0_BASE,CLA_TASKFLAG_1); // Rodar CLA
            protocolSendData(SCIO_BASE, &u, sizeof(float)); // Enviar ação de controle ao PLECS
        }
    }
}

__interrupt void cla1Isr1 ()
{
    Interrupt_clearACKGroup(INT_myCLA01_INTERRUPT_ACK_GROUP);
}
