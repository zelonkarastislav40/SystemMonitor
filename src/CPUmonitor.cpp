#include "CPUmonitor.h"
#include <fstream>
#include <sstream>
#include <string>

bool CPUmonitor::readCpuInfo()
{

	std::ifstream cpuFile("/proc/stat");

	if (!cpuFile.is_open())
	{
	    return false;
	}
	std::string line;
	values.fill(0);
	bool cpuRead = false;


	while(std::getline(cpuFile, line)){

		std::istringstream iss(line);

		std::string key;		
		iss >> key;
		if (key == "cpu"){
			cpuRead = true;			
			for (int i = 0; i < 8; i++){				
				if (!(iss >> values[i])){
					return false;
				}
			}
			break;
		}
	}


	if (!cpuRead)
	{
		return false;
	}
	return true;
	

}

bool CPUmonitor::calculateValues()
{
	if (!initialReadDone){
		currentTotal = 0;
		initialReadDone = true;
		for(int i = 0; i < 8;i++)
		{
			currentTotal += values[i];
		}
		currentIdle = values[3] + values[4];
	}

	else{
		previousIdle = currentIdle;
		previousTotal = currentTotal;
		currentTotal = 0;
		for(int i = 0; i < 8;i++)
		{
			currentTotal += values[i];
		}
		currentIdle = values[3] + values[4];

		unsigned long long totalDiff = currentTotal - previousTotal;
		unsigned long long idleDiff = currentIdle - previousIdle;
		if (totalDiff != 0 && idleDiff <= totalDiff){
			usage = (static_cast<double>(totalDiff - idleDiff) / totalDiff) * 100;
		}
		else
		{
			return false;
		}

	}	
	return true;
}

double CPUmonitor::getCpuUsage() const
{
	return usage;
}