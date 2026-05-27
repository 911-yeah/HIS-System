#ifndef DOCTOR_MANAGER_H
#define DOCTOR_MANAGER_H

#include "common.h"

// 医生管理主菜单
void adminDoctorManager(AppSystem *sys, Department *dept_head);

// 查看所有医生
void adminShowDoctor(Doctor *doc_head);

// 新增医生
void adminAddDoctor(AppSystem *sys, Department *dept_head);
// 删除医生
void adminDeleteDoctor(AppSystem *sys, Department *dept_head); 

// 信息管理子菜单
void adminDoctorInfoCRUD(AppSystem *sys, Department *dept_head);
// 修改基础信息（姓名/性别/电话/专长）
void adminEditDoctorBasicInfo(AppSystem *sys);

// 修改科室
void adminChangeDoctorDept(AppSystem *sys);
// 修改职称 & 挂号费
void adminChangeDoctorTitleAndFee(AppSystem *sys);
// 修改出诊星期
void adminChangeDoctorWorkWeek(AppSystem *sys);

// 修改账号密码
void adminChangeDoctorAccount(AppSystem *sys);

// 请假管理
void adminChangeDoctorStatus(AppSystem *sys);
void adminAddLeave(AppSystem *sys);
void adminShowAllLeave(AppSystem *sys);
void adminDeleteLeave(AppSystem *sys);

// 保存医生
void saveDoctor(Doctor *doc_head);

#endif
