#include <stdio.h>
#include <stdlib.h>
// 引入自定义头文件：包含系统结构体、各模块功能声明
#include "common.h"
#include "file.h"
#include "admin.h"
#include "medicalstaff.h"
#include "department.h"
#include "doctor.h"
#include "room.h"
#include "tool.h"
#include "patient.h"
#include "drug.h"

// 整个项目唯一的全局系统实例
// 存储所有业务数据链表头、系统时间等核心信息
AppSystem sys;

/**
 * @brief 打印格式化时间（年-月-日 时:分）
 * @param dt 要打印的时间结构体
 */
void printTime(DateTime dt) {
    printf("%04d-%02d-%02d %02d:%02d",
           dt.year, dt.month, dt.day, dt.hour, dt.min);
}

// 系统全局配置变量（真实定义，common.h中为extern声明）
int MAX_APPOINT_DAYS = 3;            // 最大可预约天数
int MEDICINE_WARNING_THRESHOLD = 10; // 药品库存预警阈值

/**
 * @brief 退出系统前统一保存所有数据到文件
 * @param sys 系统总结构体指针
 */
void saveAllData(AppSystem *sys) {
    // 调用各模块保存函数，将内存数据写入文件
    saveDoctor(sys->doc_head);           // 保存医生数据
    savePatients(sys->pat_head);         // 保存患者数据
    saveRegistration(sys->reg_head);     // 保存挂号数据
    saveConsultation(sys->consult_head); // 保存看诊数据
    saveExamination(sys->exam_head);     // 保存检查数据
    saveHospitalization(sys->hosp_head); // 保存住院数据
    saveWard(sys->ward_head);            // 保存病房数据
    saveBed(sys->bed_head);              // 保存床位数据
}

int main(int argc, char *argv[]) {

    // 1. 系统初始化：清空所有链表头、初始化基础状态
    initSystem(&sys);
    // 获取系统当前时间，存入总结构体
    getCurrentTime(&sys.current_time);

    // ====================== 数据加载模块 ======================
    printf("\n=====================================\n");
    printf("        正在加载系统数据...\n");
    printf("=====================================\n");

    // 从文件读取所有业务数据，赋值给系统结构体对应链表头
    sys.admin_head        = readAdmin();            // 读取管理员
    sys.dept_head         = readDepartment();       // 读取科室
    sys.doc_head          = readDoctor();           // 读取医生
    sys.pat_head          = readPatient();          // 读取患者
    sys.staff_head        = readMedicalStaff();     // 读取医务人员
    sys.reg_head          = readRegistration();     // 读取挂号
    sys.ward_head         = readWard();             // 读取病房
    sys.bed_head          = readBed();              // 读取床位
    sys.hosp_head         = readHospitalization();  // 读取住院
    sys.check_item_head   = readCheckItem();        // 读取检查项目
    sys.consult_head	  = readConsultation();     // 读取看诊记录
    sys.med_head    	  = readMedicine();         // 读取药品
    sys.exam_head 	 	  = readExamination();      // 读取检查记录
    sys.order_head		  = readDrugOrder();        // 读取发药主单
    sys.item_head 		  = readDrugItem();         // 读取发药明细
    sys.leave_head        = readLeave();            // 读取医生请假记录
    loadStockLog(&sys);                             // 读取药品出入库日志

    // 系统自动处理
    initDoctorTodayState(&sys);        // 初始化医生当日接诊状态
    autoMarkExpiredReg(&sys);          // 自动标记过期挂号单
	autoMarkExpiredExamination(&sys);   // 自动过期检查单
	autoMarkExpiredDrugOrder(&sys);     // 自动过期药单
    // 数据关联绑定：建立各结构体之间的链表关系（核心逻辑）
    bindDoctorToDept(sys.dept_head, sys.doc_head);       // 医生绑定到对应科室
    bindWardToDept(sys.dept_head, sys.ward_head);        // 病房绑定到对应科室
    bindRegistration(&sys);                              // 挂号关联患者、医生
//    bindBedToWard(sys.ward_head, sys.bed_head);          // 床位绑定到对应病房
    bindHospitalization(&sys);                           // 住院关联患者、床位
    bindConsultation(&sys);                              // 看诊关联挂号、医生
    bindDrug(&sys);                                      // 发药单关联明细、患者
    bindMedicine(&sys);                                  // 药品绑定到对应科室
    bindExamination(&sys);                               // 检查关联医生、患者
    bindLeaveToDoctor(sys.doc_head, sys.leave_head);     // 请假记录绑定到对应医生

    // 数据加载完成提示
    printf("=====================================\n");
    printf("        所有数据加载完毕！\n");
    printf("=====================================\n\n");
    system("pause"); // 暂停，按任意键继续

    // 2. 系统主循环：身份选择菜单（死循环，直到选择退出）
    int choice;
    while (1) {
        system("cls"); // 清屏
        // 打印主界面菜单
        printf("=====================================================\n");
        printf("||                   医院管理系统                  ||\n");
        printf("||=================================================||\n");
        printf("||                请选择您的登录身份               ||\n");
        printf("||=================================================||\n");
        printf("||                  1. 患者注册登录                ||\n");
        printf("||                  2. 医生登录                    ||\n");
        printf("||                  3. 医务人员登录                ||\n");
        printf("||                  4. 管理员登录                  ||\n");
        printf("||                  0. 退出系统                    ||\n");
        printf("=====================================================\n");
        printf("请输入选项：");
        
        // 获取用户输入（带重试的安全输入函数）
        choice = putin_int_retry();

        // 根据用户选择执行对应功能
        switch (choice) {
            case 1:
                // 患者入口：注册 + 登录
                system("cls || clear");
                patientEntry(sys.pat_head, &sys);
                break;
            case 2:
                // 医生登录，登录成功进入医生菜单
                system("cls || clear");
                Doctor* current_doc = doctorLogin(&sys);
                if (current_doc != NULL) {
                    doctorMenu(current_doc,&sys);
                }
                break;
            case 3:
                // 医务人员登录，登录成功进入医护菜单
                system("cls || clear");
                MedicalStaff* current_staff = staffLogin(sys.staff_head);
                if (current_staff != NULL) {
                    staffMenu(current_staff, &sys);
                }
                break;
            case 4:
                // 管理员登录，登录成功进入管理员菜单
                system("cls || clear");
                Admin* current_admin = adminLogin(sys.admin_head);
                if (current_admin) {
                    adminMenu(current_admin, sys.dept_head, sys.doc_head, sys.pat_head, sys.staff_head, sys.ward_head, sys.bed_head,sys.med_head,&sys);
                }
                break;

            // ====================== 退出系统：自动保存所有数据 ======================
            case 0:
                system("cls || clear");
                printf("=====================================================\n");
                printf("               正在保存所有数据...\n");
                printf("=====================================================\n");

                // 调用统一保存函数，写入文件
                saveAllData(&sys);
                // 释放系统所有内存，防止内存泄漏
                freeAllSystem(&sys);  
                printf("=====================================================\n");
                printf("               所有数据保存完成！\n");
                printf("               感谢使用本系统\n");
                printf("=====================================================\n");
                return 0; // 退出主函数，程序结束

            default:
                // 无效输入处理
                printf("输入错误，请重新选择！\n");
                system("pause");
                system("cls");
        }
    }
    // 理论上不会执行到这里
    return 0;
}
