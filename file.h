#ifndef FILE_H
#define FILE_H
#include "common.h"
void initSystem(AppSystem *sys);
Registration* readRegistration(); 

Hospitalization* readHospitalization(); 
CheckItem* readCheckItem();
void bindRegistration(AppSystem *sys);
void bindHospitalization(AppSystem *sys);
void bindConsultation(AppSystem *sys);
void bindExamination(AppSystem *sys);
void getCurrentTime(DateTime *dt);
Consultation* readConsultation();
Examination* readExamination();
void loadSysConfig();
void saveSysConfig();
void loadStockLog(AppSystem *sys);

void savePatients(Patients* head);
void saveRegistration(Registration* head);
void saveConsultation(Consultation* head);
void saveExamination(Examination* head);
void saveHospitalization(Hospitalization* head);
void saveWard(Ward* head);
void saveBed(Bed* head);
void freeBed(Bed *head);
void freeWard(Ward *head);
void freeLeave(Leave *head);
void freeDoctor(Doctor *head);
void freePatients(Patients *head);
void freeRegistration(Registration *head);
void freeConsultation(Consultation *head);
void freeExamination(Examination *head);
void freeHospitalization(Hospitalization *head);
void freeDrugOrder(DrugOrder *head);
void freeDrugItem(DrugItem *head);
void freeMedicine(Medicine *head);
void freeDepartment(Department *head);
void freeMedicalStaff(MedicalStaff *head);
void freeAdmin(Admin *head);
void freeCheckItem(CheckItem *head);
void freeStockLog(StockLog *head);

// 总释放函数（一次性释放所有）
void freeAllSystem(AppSystem *sys);
#endif


