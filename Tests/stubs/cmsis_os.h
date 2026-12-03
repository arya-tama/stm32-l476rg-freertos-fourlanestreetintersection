/*
 * Host-side stand-in for CMSIS-RTOS2. The mutex just counts how often it is
 * held, so the tests can check that every lock is released.
 */
#ifndef STUB_CMSIS_OS_H
#define STUB_CMSIS_OS_H

#include <stdint.h>

typedef int* osMutexId_t;
typedef int osStatus_t;
#define osOK 0
#define osWaitForever 0xFFFFFFFFU

static inline osStatus_t osMutexAcquire(osMutexId_t mutex, uint32_t timeout)
{
	(void)timeout;
	++*mutex;
	return osOK;
}

static inline osStatus_t osMutexRelease(osMutexId_t mutex)
{
	--*mutex;
	return osOK;
}

#endif
