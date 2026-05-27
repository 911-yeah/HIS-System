#ifndef DEPARTMENT_H
#define DEPARTMENT_H
#include "common.h"
Department* readDepartment();
void bindDoctorToDept(Department* dept_head, Doctor* doc_head);
void bindWardToDept(Department *dept_head, Ward *ward_head);
void bindMedicine(AppSystem* sys);
#endif
