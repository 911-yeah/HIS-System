#ifndef ADMIN_H
#define ADMIN_H

#include "common.h"

Admin* readAdmin();
Admin* adminLogin(Admin* admin_head);
// admin.h 里的声明，必须和 .c 里的定义参数顺序、类型完全一致
void adminMenu(Admin* self, 
               Department* dept_head, 
               Doctor* doc_head, 
               Patients* pat_head, 
               MedicalStaff* staff_head,
               Ward* ward_head,
               Bed* bed_head,
               Medicine* med_head,
               AppSystem *sys);  // 加上这个新参数
void showAllConsultations();
void adminShowAllMedicine(AppSystem *sys);
void setMaxAppointDays();
void setMedicineWarningThreshold(AppSystem *sys);
void adminShowDept(Department* dept_head);
void adminShowStaff(MedicalStaff* staff_head, Department* dept_head);
void adminShowMedicine(Medicine* med_head);
void adminPredictionMenu(AppSystem *sys);
void predictBedDemand(AppSystem *sys);
void predictDoctorWorkload(AppSystem *sys);
void setMaxAppointDays() ;
#endif
