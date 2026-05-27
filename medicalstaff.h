#ifndef MEDICALSTAFF_H
#define MEDICALSTAFF_H

#include "common.h"
void nurseHandleAdmit(MedicalStaff *self, AppSystem *sys);
MedicalStaff* readMedicalStaff();
MedicalStaff* staffLogin(MedicalStaff* staff_head);
void staffMenu(MedicalStaff* self, AppSystem *sys);
void nurseShowMyPatients(MedicalStaff *self, AppSystem *sys);
void nurseHandleDischarge(MedicalStaff *self, AppSystem *sys);
void staffShowMyExamination(MedicalStaff *self);
// 新增：检查功能函数声明
void staffShowAllWaitingExamination(AppSystem *sys, MedicalStaff *self);
void staffDoCheckResult(AppSystem *sys, MedicalStaff *self);
void staffShowMyDrugItem(MedicalStaff *self,AppSystem *sys);
void staffShowAllWaitDrugOrder(AppSystem *sys);
void staffTakeDrug(AppSystem *sys, MedicalStaff *self);
void nurseCleanBed(AppSystem *sys); 
void autoMarkExpiredExamination(AppSystem *sys); 
void autoMarkExpiredDrugOrder(AppSystem *sys); 
#endif
