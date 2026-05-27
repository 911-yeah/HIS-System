#ifndef DRUG_H
#define DRUG_H
#include "common.h"
Medicine* readMedicine();
DrugOrder* readDrugOrder(); 
DrugItem* readDrugItem();
void bindDrug(AppSystem* sys);
void showMedicineWarning(AppSystem *sys) ;
// 药房管理功能函数
// 出入库管理（加上 Admin* self）
void medicineStockManager(AppSystem *sys, Admin* self);    // 出入库+时间查询
void medicineEditManager(AppSystem *sys);        // 药品增删改
void medicineShowAllOrders(AppSystem *sys);      // 查看发药单
void medicineSearchMulti(AppSystem *sys);        // 多维度查询
void medicineStatistics(AppSystem *sys);         // 统计
void modifyMedicine(AppSystem *sys);
void deleteMedicine(AppSystem *sys);
void addMedicine(AppSystem *sys);
void queryStockLogByTime(AppSystem *sys);
void showAllStockLog(AppSystem *sys);
void stockIn(AppSystem *sys, Admin* self);
void stockOut(AppSystem *sys, Admin* self);
#endif
