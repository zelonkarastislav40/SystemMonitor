#ifndef CPUMONITOR_H
#define CPUMONITOR_H
#include <array>

class CPUmonitor
{
public:
	bool readCpuInfo();
	bool calculateValues();
	double getCpuUsage() const;
private:
	bool initialReadDone = false;
	unsigned long long currentTotal = 0;
	unsigned long long previousTotal = 0;
	unsigned long long currentIdle = 0;
	unsigned long long previousIdle = 0;
	std::array<unsigned long long, 8> values{};
	double usage = 0;

};


#endif