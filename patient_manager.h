#ifndef PATIENT_MANAGER_H
#define PATIENT_MANAGER_H
#include "common.h"

void adminPatientManager(AppSystem *sys, Department* dept_head);
void adminPatientEdit(AppSystem *sys);
void adminMedicalRecordEdit(AppSystem *sys);
void adminPatientSearchMulti(AppSystem *sys, Department *dept_head);
void adminPatientQueryByTime(AppSystem *sys);
void adminShowPatient(Patients* head);

// 声明内部私有函数
void manageRegistration(AppSystem *sys, Patients *p);
void manageConsultation(AppSystem *sys, Patients *p);
void manageExamination(AppSystem *sys, Patients *p);
void manageHospitalization(AppSystem *sys, Patients *p);
#endif




