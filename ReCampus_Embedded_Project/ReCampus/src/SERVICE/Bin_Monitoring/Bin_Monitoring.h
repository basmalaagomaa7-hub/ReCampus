#ifndef BIN_MONITORING_H
#define BIN_MONITORING_H

#include "../../CONFIG/Project_Config.h"

void BinMonitoring_Init();
float BinMonitoring_GetFillLevel(WasteType wasteType);
bool BinMonitoring_IsFull(WasteType wasteType);
void BinMonitoring_CheckAll();

#endif
