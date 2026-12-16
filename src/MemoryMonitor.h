#ifndef MEMORYMONITOR_H
#define MEMORYMONITOR_H

#include <string>

class MemoryMonitor
{
public:
	bool readMemoryInfo();
	double getUsedMemoryPerc() const;
	unsigned long long getTotalMemory() const;
	unsigned long long getAvailableMemory() const;

private:
    unsigned long long totalMemoryKB = 0;
    unsigned long long availableMemoryKB = 0;
    double usedMemoryPerc = 0;
};

#endif