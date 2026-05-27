#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 系统全局配置声明
extern int MAX_APPOINT_DAYS;        // 最大可预约天数
extern int MEDICINE_WARNING_THRESHOLD; // 药品库存预警阈值

// ====================== 1. 科室结构体 ======================
// 存储科室基础信息，关联该科室下的医生、药品、病房
typedef struct Department {
    int dept_id;                         // 科室唯一编号
    char dept_name[30];                  // 科室名称
    struct Doctor *doctor_list;          // 该科室下的医生链表
    struct Medicine *medicine_list;      // 该科室下的药品链表
    struct Ward *ward_list;              // 该科室下的病房链表
    struct Department *next;             // 全局链表指针
} Department;

// ====================== 2. 病房结构体 ======================
// 存储病房信息，区分全局链表 + 科室内部链表
typedef struct Ward {
    int ward_id;                         // 病房唯一编号
    int dept_id;                         // 所属科室编号
    char ward_name[30];                  // 病房名称
    int type;                            // 病房类型
    int care_level;                      // 护理等级
    int room_type;                       // 房间类型
    int total_bed;                       // 总床位数
    int used_bed;                        // 已使用床位数
    float bed_price;                     // 床位单价

    struct Bed* bed_list;                // 该病房下的床位链表

    struct Ward* next;                   // 全局链表指针
    struct Ward* next_dept;              // 科室内部链表指针
} Ward;

// ====================== 3. 床位结构体 ======================
// 存储床位信息，标记使用状态，绑定患者
typedef struct Bed {
    int bed_id;                          // 床位唯一编号
    int ward_id;                         // 所属病房编号
    char bed_no[20];                     // 床位显示编号（如 101-1）

    int status;                          // 1=空闲 2=已占用 3=待清理
    int patient_id;                      // 绑定的患者ID

    struct Bed *next;                    // 全局链表指针
    struct Bed *next_ward;               // 病房内部链表指针
} Bed;

// ====================== 4. 药品结构体 ======================
// 存储药品全量信息：库存、价格、处方类型、归属科室
typedef struct Medicine {
    int med_id;                          // 药品唯一编号
    char common_name[50];                // 药品通用名
    char trade_name[50];                 // 药品商品名
    char alias[50];                      // 药品别名
    char spec[30];                       // 规格
    char unit[10];                       // 计量单位
    float buy_price;                     // 采购价
    float sell_price;                    // 售价
    int stock;                           // 当前库存
    int threshold;                       // 库存警戒阈值
    int dept_id;                         // 归属科室编号
    int is_prescription;                 // 0=非处方药 1=处方药
    int status;                          // 0=正常 1=低于警戒库存
    struct Medicine *next;               // 全局链表指针
    struct Medicine *next_dept;          // 科室内部链表指针
} Medicine;

// ====================== 5. 发药主单结构体 ======================
// 患者发药总单据，关联发药明细
typedef struct DrugOrder {
    int do_id;                           // 发药单唯一编号
    int reg_id;                          // 关联挂号单编号
    int patient_id;                      // 患者编号
    int doctor_id;                       // 开单医生编号
    int staff_id;                        // 发药人员编号
    char create_time[30];                // 开单时间
    int status;                          // 0=待发药 1=已发药 2=已过期
    struct DrugItem *item_list;          // 发药明细链表
    struct DrugOrder *next_global;       // 全局链表指针
    struct DrugOrder *next_patient;      // 患者个人发药单链表
    struct DrugOrder *next_doctor;       // 医生开单发药单链表
} DrugOrder;

// ====================== 6. 发药明细结构体 ======================
// 每一笔发药的具体药品、数量、金额
typedef struct DrugItem {
    int item_id;                         // 发药明细唯一编号
    int do_id;                           // 关联发药主单编号
    int med_id;                          // 药品编号
    int quantity;                        // 发药数量
    float total_price;                   // 该药品总金额
    int staff_id;                        // 操作发药人员编号
    char take_time[30];                  // 发药时间
    int status;                          // 0=未发 1=已发
    struct DrugItem *next_global;        // 全局链表指针
    struct DrugItem *next_order;         // 所属发药单内部链表
    struct DrugItem *next_stuff;         // 发药人员操作链表
} DrugItem;

// ====================== 7. 药品出入库记录 ======================
// 记录药品采购、发药等所有库存变动日志
typedef struct StockLog {
    char time[30];                       // 记录时间
    int med_id;                          // 药品编号
    char type[10];                       // 操作类型：入库/出库
    char business[20];                   // 业务类型：采购/发药
    int quantity;                        // 变动数量
    float price;                         // 操作单价
    float money;                         // 操作总金额
    int oper_id;                         // 操作员编号
    char batch[20];                      // 药品批号

    struct StockLog *next;               // 全局链表指针
} StockLog;

// ====================== 8. 患者结构体 ======================
// 患者个人信息，关联所有业务记录
typedef struct Patients {
    int id;                              // 患者唯一编号
    char name[20];                       // 姓名
    char gender[6];                      // 性别
    int age;                             // 年龄
    char phone[20];                      // 联系电话
    char idCard[20];                     // 身份证号
    char password[7];                    // 6位数字登录密码

    struct Registration  *reg_list;      // 挂号记录链表
    struct Consultation  *consult_list;  // 看诊记录链表
    struct Examination   *exam_list;     // 检查记录链表
    struct Hospitalization *hosp_list;   // 住院记录链表
    struct DrugOrder *order_list;        // 发药单链表

    struct Patients *next;               // 全局链表指针
} Patients;

// ====================== 9. 医生请假结构体 ======================
typedef struct Leave {
    int leave_id;                        // 请假单编号
    int doctor_id;                       // 请假医生编号
    char name[30];                       // 医生姓名
    char start_date[30];                 // 请假开始日期
    char start_time[30];                 // 请假开始时间
    char end_date[30];                   // 请假结束日期
    char end_time[30];                   // 请假结束时间
    char reason[50];                     // 请假原因

    struct Leave *next;                  // 全局请假链表
    struct Leave *next_doctor;           // 医生个人请假链表
} Leave;

// ====================== 10. 医生结构体 ======================
// 医生信息，关联接诊、看诊、开单、请假
typedef struct Doctor {
    int id;                              // 医生唯一编号
    char name[30];                       // 姓名
    char gender[10];                     // 性别
    int title;                           // 职称
    int dept_id;                         // 所属科室编号
    char account[30];                    // 登录账号
    char password[30];                   // 登录密码
    char phone[30];                      // 联系电话
    char major[50];                      // 专业/擅长
    char work_time[50];                  // 出诊时间
    int fee;                             // 挂号费
    int max_accept;                      // 每日最大接诊数
    int state;                           // 在职/请假等状态

    struct Registration  *reg_list;      // 接诊挂号链表
    struct Consultation  *consult_list;  // 看诊记录链表
    struct Examination   *exam_list;     // 开具检查链表
    struct Hospitalization *hosp_list;   // 开具住院链表
    struct DrugOrder *order_list;        // 开具发药单链表
    struct Leave *leave_list;            // 请假记录链表

    struct Doctor *next;                 // 全局医生链表
    struct Doctor *next_dept;            // 科室内部医生链表
} Doctor;

// ====================== 11. 医务人员结构体 ======================
// 护士/医技人员，负责检查、住院、发药业务
typedef struct MedicalStaff {
    int id;                              // 人员唯一编号
    char name[20];                       // 姓名
    char gender[6];                      // 性别
    char phone[20];                      // 联系电话
    char account[30];                    // 登录账号
    char password[30];                   // 登录密码
    int dept_id;                         // 所属科室编号

    struct Examination* exam_list;       // 负责的检查项目
    struct Hospitalization* hosp_list;   // 负责的住院患者
    struct MedicalStaff* next;           // 全局人员链表
    struct DrugOrder *order_list;        // 待处理发药单
    struct DrugItem  *item_list;         // 已完成发药明细
} MedicalStaff;

// ====================== 12. 管理员结构体 ======================
typedef struct Admin {
    int id;                              // 管理员编号
    char name[20];                       // 姓名
    char account[30];                    // 登录账号
    char password[30];                   // 登录密码
    struct Admin* next;                  // 全局链表
} Admin;

// ====================== 13. 挂号结构体 ======================
// 患者挂号信息：预约/现场/急诊
typedef struct Registration {
    int reg_id;                          // 挂号单编号
    int patient_id;                      // 患者编号
    int dept_id;                         // 科室编号
    int doctor_id;                       // 医生编号
    char doctor_name[50];                // 医生姓名
    char reg_time[30];                   // 挂号/预约时间

    int time_slot;                       // 0=上午 1=下午
    int reg_mode;		                // 0=预约 1=现场 2=急诊
    float reg_fee;                       // 挂号费用
    int status;                          // 挂号状态

    struct Registration *next_patient;   // 患者个人挂号链表
    struct Registration *next_doctor;    // 医生接诊挂号链表
    struct Registration *next_global;    // 全局挂号链表
} Registration;

// ====================== 14. 看诊结构体 ======================
// 医生看诊记录：症状、诊断、医嘱、检查
typedef struct Consultation {
    int consult_id;                      // 看诊记录编号
    int reg_id;                          // 关联挂号单
    int patient_id;                      // 患者编号
    int doctor_id;                       // 医生编号
    char doctor_name[50];                // 医生姓名
    int dept_id;                         // 科室编号
    char consult_time[30];               // 看诊时间
    char symptom[200];                   // 症状描述
    char diagnosis[200];                 // 诊断结果
    char advice[200];                    // 医嘱
    int need_check;                      // 0=无需检查 1=需要检查
    char check_item[100];                // 开具的检查项目
    char check_result[200];              // 检查结果
    int status;                          // 看诊状态

    struct Consultation *next_patient;   // 患者个人看诊链表
    struct Consultation *next_doctor;    // 医生看诊记录链表
    struct Consultation *next_global;    // 全局看诊链表
} Consultation;

// ====================== 15. 检查结构体 ======================
// 检查申请、执行、结果、过期状态
typedef struct Examination {
    int exam_id;                         // 检查单编号
    int consult_id;                      // 关联看诊记录
    int reg_id;                          // 关联挂号单
    int patient_id;                      // 患者编号
    int doctor_id;                       // 开单医生
    int staff_id;                        // 执行检查人员
    char exam_type[50];                  // 检查类型/名称
    char create_time[30];                // 检查单创建时间（开单时间）
    char exam_time[30];                  // 检查执行时间
    char exam_result[300];               // 检查结果
    float exam_fee;                      // 检查费用
    int status;                          // 0=未检查 1=已完成 2=已过期

    struct Examination *next_patient;    // 患者个人检查链表
    struct Examination *next_doctor;     // 医生开单检查链表
    struct Examination *next_staff;      // 医技人员执行链表
    struct Examination *next_global;     // 全局检查链表
} Examination;

// ====================== 16. 检查项目基础配置 ======================
// 系统预设检查项目及费用
typedef struct CheckItem {
    int check_id;                        // 检查项目编号
    int dept_id;                         // 所属科室
    char name[50];                       // 检查名称
    float fee;                           // 检查费用
    struct CheckItem* next;              // 全局链表
} CheckItem;

// ====================== 17. 住院结构体 ======================
// 患者入院、出院、床位、费用记录
typedef struct Hospitalization {
    int hosp_id;                         // 住院单编号
    int consult_id;                      // 关联看诊记录
    int patient_id;                      // 患者编号
    int doctor_id;                       // 开具住院医生
    int staff_id;                        // 负责医护人员
    int dept_id;                         // 住院科室
    char in_time[30];                    // 入院时间
    char out_time[30];                   // 出院时间
    char room_no[20];                    // 病房号
    char bed_no[20];                     // 床位号
    float hosp_fee;                      // 住院总费用
    int status;                          // 住院中/已出院

    struct Hospitalization *next_patient;// 患者住院链表
    struct Hospitalization *next_doctor; // 医生开具住院链表
    struct Hospitalization *next_staff;  // 医护负责住院链表
    struct Hospitalization *next_global; // 全局住院链表
} Hospitalization;

// ====================== 精确时间结构体 ======================
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int min;
    int sec;
} DateTime;

// ====================== 系统总结构体 ======================
// 封装所有链表头，统一管理系统全部数据
typedef struct {
    Department*     dept_head;           // 科室
    Medicine*       med_head;            // 药品
    Patients*       pat_head;            // 患者
    Doctor*         doc_head;            // 医生
    MedicalStaff*   staff_head;          // 医护人员
    Admin*          admin_head;          // 管理员

    Registration*   reg_head;            // 挂号
    Consultation*   consult_head;        // 看诊
    Examination*    exam_head;           // 检查
    CheckItem*      check_item_head;     // 检查项目
    Hospitalization* hosp_head;          // 住院
    DrugOrder*      order_head;          // 发药单
    DrugItem*       item_head;           // 发药明细
    Leave*          leave_head;          // 医生请假

    Ward*           ward_head;           // 病房
    Bed*            bed_head;            // 床位
    StockLog*       stock_log_head;      // 库存日志
    DateTime        current_time;        // 系统当前时间
} AppSystem;

#endif
