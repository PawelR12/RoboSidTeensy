/**
/   _           __
/  |_) _ |_  _ (_  o  _|
/  | \(_)|_)(_)__) | (_|
/
/   @date: 21.10.2026
/   @author: pawrap
/   @brief: Debug service that enables dev shell
*/

#include <DebugService/DevShell.hpp>
#include <Logger/Logger.hpp>
#include <Arduino.h>

#define INTERNAL_LED 13

using namespace services;
DevShell::DevShell(const char *serviceName, configSTACK_DEPTH_TYPE stackDepth,
                     const UBaseType_t servicePriority,
                     StackType_t *stackBuffer, StaticTask_t *taskBuffer,
                     HardwareSerial& hwSerial)
    : ServiceTemplate(serviceName, stackDepth, servicePriority, stackBuffer,
                      taskBuffer),
      m_Serial(hwSerial)
{
}

void DevShell::task()
{
    LOG_INF("Devshell has been started");
    uint8_t incomingByte = 0;
    while (true)
    {
        if(m_Serial.available())
        {
            incomingByte = Serial1.read(); 
            if(incomingByte == "H")
            {
                LOG_DBG("Received H");
            }
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
