/**
/   _           __
/  |_) _ |_  _ (_  o  _|
/  | \(_)|_)(_)__) | (_|
/
/   @date: 11.20.2025
/   @author: pawrap
/   @brief: Simple service to blink LED
*/
#include "LoggerService.hpp"
#include <LoggerService/LoggerService.hpp>

using namespace services;

namespace
{
    u8 _clampLog(u8 logSize, u8 maxLogSize)
    {
        if(logSize > maxLogSize)
        {
            return maxLogSize;
        }
        return logSize;
    }
}

LoggerService::LoggerService(const char *serviceName,
                             configSTACK_DEPTH_TYPE stackDepth,
                             const UBaseType_t servicePriority,
                             StackType_t *stackBuffer, StaticTask_t *taskBuffer,
                             loggerSettings settings, QueueHandle_t loggerQueue,
                             usb_serial_class& hwSerial)
    : ServiceTemplate(serviceName, stackDepth, servicePriority, stackBuffer,
                      taskBuffer),
      m_Settings(settings), m_LoggerQ(loggerQueue), m_Serial(hwSerial)
{
}

void LoggerService::task()
{
    m_Serial.begin(9600);
    while (true)
    {
        if (xQueueReceive(m_LoggerQ, &m_LogMessage, portMAX_DELAY) == pdPASS)
        {
            flushUart();
        }
    }
}

void LoggerService::flushUart()
{
    // TODO: improvments -> we can check out how logs are flushed and see if it uses DMA or IRQ
    u8 logSize = _clampLog(m_LogMessage.size, m_MaxLogSize);
    for(u8 i = 0; i < logSize; i++)
    {
        m_Serial.print(m_LogMessage.buf[i]);
    }
    if(logSize == m_MaxLogSize)
    {
        m_Serial.print("\r\n");
    }
}