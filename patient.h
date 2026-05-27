#ifndef PATIENT_H
#define PATIENT_H
#include "common.h"
void patientShowMyReg(Patients *self);
Patients* readPatient();
Patients* patientLogin(Patients* pat_head);
void patientAddReg(AppSystem *sys, Patients *self);
void patientMenu(Patients* self,AppSystem *sys);
Patients* patientRegister(Patients** pat_head);
void patientEntry(Patients* pat_head, AppSystem *sys);
void patientShowMyRecords(Patients *self, AppSystem *sys);
void patientShowMyConsult(Patients *self);
void patientShowMyExam(Patients *self);
void patientShowMyHosp(Patients *self);
void patientShowMyExamination(Patients *self);
void patientShowMyDrugOrders(Patients *self, AppSystem *sys);
void patientUpdatePassword(Patients* self, Patients* pat_head); 
#endif


