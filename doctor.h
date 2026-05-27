#ifndef DOCTOR_H
#define DOCTOR_H
#include "common.h"

// ======================== 工具函数 ========================
// 日期转星期几(1=周一,2=周二,3=周三,4=周四,5=周五,6=周六,7=周日)
int getRealWeekday(int year, int month, int day);

// ======================== 登录 & 菜单 ========================
// 医生登录验证
Doctor* doctorLogin(AppSystem *sys);
// 从文件读取医生数据
Doctor* readDoctor();
// 医生主功能菜单
void doctorMenu(Doctor* self, AppSystem *sys);
// 显示医生个人信息
void showDoctorInfo(Doctor *self);
void doctorChangeSelfAccountPwd(AppSystem *sys, Doctor *self); 
// ======================== 子菜单 ========================
// 挂号/看诊/检查 菜单
void doctorMenu_RegAndTreat(Doctor* self, AppSystem *sys);
// 挂号/看诊/检查 仅查看模式（不出诊时使用）
void doctorMenu_RegAndTreat_OnlyView(Doctor* self, AppSystem *sys);
// 住院管理菜单
void doctorMenu_Hospital(Doctor* self, AppSystem *sys);
// 药品与检查管理菜单
void doctorMenu_MedAndExam(Doctor* self, AppSystem *sys);

// ======================== 核心业务功能 ========================
// 医生接诊（诊断/开检查/填结果）
void doctorTreatPatient(AppSystem *sys, Doctor *self);
// 医生开具住院申请
void doctorAddHospital(Doctor *self, AppSystem *sys);
// 医生开具处方单
void doctorCreateDrugOrder(Doctor *self, AppSystem *sys);

// ======================== 查看类功能 ========================
// 查看个人挂号记录
void doctorShowMyReg(Doctor *self);
// 查看个人就诊记录
void doctorShowMyConsult(Doctor *self);
// 查看个人检查记录
void doctorShowMyExamination(Doctor *self);
// 查看个人住院记录
void doctorShowMyHospital(Doctor *self);
// 查看个人处方记录
void doctorShowMyDrugOrders(Doctor *self, AppSystem *sys);
// 查看个人请假记录
void doctorShowMyLeave(Doctor* self);

// ======================== 请假管理 ========================
// 读取医生请假数据
Leave* readLeave();
// 绑定请假记录到对应医生
void bindLeaveToDoctor(Doctor* doc_head, Leave* leave_head);

// ======================== 系统自动处理 ========================
// 自动标记超时未就诊的挂号
void autoMarkExpiredReg(AppSystem *sys);
// 初始化医生当日接诊状态
void initDoctorTodayState(AppSystem *sys);

#endif
