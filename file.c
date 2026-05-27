#include "common.h"
// 获取当前系统时间
#include <time.h>
#include "file.h"

void getCurrentTime(DateTime *dt) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    dt->year = t->tm_year + 1900;
    dt->month = t->tm_mon + 1;
    dt->day = t->tm_mday;
    dt->hour = t->tm_hour;
    dt->min = t->tm_min;
}
// 初始化整个系统：把所有链表头置为 NULL

void initSystem(AppSystem *sys)
{
    sys->dept_head      = NULL;
    sys->med_head       = NULL;
    sys->pat_head       = NULL;
    sys->doc_head       = NULL;
    sys->staff_head     = NULL;
    sys->admin_head     = NULL;
    sys->reg_head       = NULL;
    sys->consult_head   = NULL;
    sys->exam_head      = NULL;
    sys->hosp_head      = NULL;
    sys->check_item_head = NULL;
    sys->order_head     = NULL;
    sys->item_head      = NULL;
    sys->leave_head     = NULL;
    sys->ward_head      = NULL;
    sys->bed_head       = NULL;
    sys->stock_log_head = NULL;
    
}
Registration* readRegistration() {
    FILE* fp = fopen("txt/registration.txt", "r");
    if (!fp) {
        printf("  【挂号】数据加载失败\n");
        return NULL;
    }

    Registration *head = NULL, *tail = NULL;
    char buf[2048];
    fgets(buf, sizeof(buf), fp); // 跳过标题

    while (fgets(buf, sizeof(buf), fp)) {
        Registration* node = (Registration*)malloc(sizeof(Registration));
        if (!node) {
            printf("  【挂号】节点创建失败\n");
            continue;
        }

        // 严格按照你的结构体顺序读取！！！
        int ret = sscanf(buf, "%d %d %d %d %s %s %d %f %d %d", 
		    &node->reg_id, 
			&node->patient_id, 
			&node->dept_id, 
			&node->doctor_id, 
		    node->doctor_name, 
			node->reg_time, 
			&node->time_slot, 
		    &node->reg_fee, 
			&node->status, 
			&node->reg_mode); 

        if (ret < 10) { free(node); continue; }
	
        // 三条链表初始化
        node->next_patient = NULL;
        node->next_doctor = NULL;
        node->next_global = NULL;

        if (!head) head = node;
        else tail->next_global = node;
        tail = node;
    }

    fclose(fp);
    printf("  【挂号】数据加载完成\n");
    return head;
}


// ====================== 绑定挂号到【患者】和【医生】（无报错静默版）======================
void bindRegistration(AppSystem *sys)
{
    if (!sys) return;
    if (sys->reg_head == NULL) return;

    // 先把所有患者和医生的挂号链表清空
    Patients *pat = sys->pat_head;
    while (pat) {
        pat->reg_list = NULL;
        pat = pat->next;
    }
    Doctor *doc = sys->doc_head;
    while (doc) {
        doc->reg_list = NULL;
        doc = doc->next;
    }

    // 再重新绑定
    Registration *reg = sys->reg_head;
    while (reg != NULL)
    {
        // 1. 挂到患者
        pat = sys->pat_head;
        while (pat && pat->id != reg->patient_id)
            pat = pat->next;
        if (pat) {
            reg->next_patient = pat->reg_list;
            pat->reg_list = reg;
        }

        // 2. 挂到医生
        doc = sys->doc_head;
        while (doc && doc->id != reg->doctor_id)
            doc = doc->next;
        if (doc) {
            reg->next_doctor = doc->reg_list;
            doc->reg_list = reg;
        }

        // 关键：一定要移动 reg 指针！
        reg = reg->next_global;
    }
}
Hospitalization* readHospitalization() {
    FILE* fp = fopen("txt/hospitalization.txt", "r");
    if (!fp) {
        printf("  【住院】数据加载失败\n");
        return NULL;
    }

    Hospitalization *head = NULL;
    Hospitalization *tail = NULL;
    char buf[1024];

    fgets(buf, sizeof(buf), fp); // 跳过标题

    while (fgets(buf, sizeof(buf), fp)) {
        Hospitalization *h = (Hospitalization*)malloc(sizeof(Hospitalization));
        if (!h) {
            printf("  【住院】节点创建失败\n");
            continue;
        }
        
        int ret = sscanf(buf, "%d %d %d %d %d %d %s %s %s %s %f %d",
            &h->hosp_id,
            &h->consult_id,
            &h->patient_id,
            &h->doctor_id,
            &h->staff_id,
            &h->dept_id,
            h->in_time,
            h->out_time,
            h->room_no,
            h->bed_no,
            &h->hosp_fee,
            &h->status
        );

        if (ret < 12) { free(h); continue; }

        h->next_patient = NULL;
        h->next_doctor = NULL;
        h->next_staff = NULL;
        h->next_global = NULL;

        if (!head) head = tail = h;
        else {
            tail->next_global = h;
            tail = h;
        }
    }
    fclose(fp);
    printf("  【住院】数据加载完成\n");
    return head;
}
// 绑定住院记录（无报错静默版）
void bindHospitalization(AppSystem *sys) {
    if (!sys) return;

    // 清空患者链表
    Patients *pat = sys->pat_head;
    while (pat) {
        pat->hosp_list = NULL;
        pat = pat->next;
    }

    // 清空医生链表
    Doctor *doc = sys->doc_head;
    while (doc) {
        doc->hosp_list = NULL;
        doc = doc->next;
    }

    // 清空医务人员链表
    MedicalStaff *staff = sys->staff_head;
    while (staff) {
        staff->hosp_list = NULL;
        staff = staff->next;
    }

    // 开始绑定
    Hospitalization *h = sys->hosp_head;
    while (h) {
        // 绑定患者
        pat = sys->pat_head;
        while (pat && pat->id != h->patient_id) pat = pat->next;
        if (pat) {
            h->next_patient = pat->hosp_list;
            pat->hosp_list = h;
        }

        // 绑定医生
        doc = sys->doc_head;
        while (doc && doc->id != h->doctor_id) doc = doc->next;
        if (doc) {
            h->next_doctor = doc->hosp_list;
            doc->hosp_list = h;
        }

        // 绑定医务人员（staff_id=0 表示未分配，不报错）
        if (h->staff_id != 0) {
            staff = sys->staff_head;
            while (staff && staff->id != h->staff_id) staff = staff->next;
            if (staff) {
                h->next_staff = staff->hosp_list;
                staff->hosp_list = h;
            }
        }

        h = h->next_global;
    }
}

CheckItem* readCheckItem() {
    FILE* fp = fopen("txt/check_item.txt", "r");
    if (!fp) {
        printf("  【检查项目】数据加载失败\n");
        return NULL;
    }

    CheckItem *head = NULL, *tail = NULL;
    char buf[512];

    // 跳过标题行
    fgets(buf, sizeof(buf), fp);

    while (fgets(buf, sizeof(buf), fp)) {
        CheckItem* node = (CheckItem*)malloc(sizeof(CheckItem));
        if (!node) {
            printf("  【检查项目】节点创建失败\n");
            continue;
        }
        
        int ret = sscanf(buf, "%d %d %s %f",
            &node->check_id,
            &node->dept_id,
            node->name,
            &node->fee
        );

        if (ret < 4) {
            free(node);
            continue;
        }

        node->next = NULL;

        // 尾插法，保证顺序不乱
        if (!head) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }

    fclose(fp);
    printf("  【检查项目】数据加载完成\n");
    return head;
}
Consultation* readConsultation() {
    FILE* fp = fopen("txt/consultation.txt", "r");
    if (!fp) {
        printf("  【问诊】数据加载失败\n");
        return NULL;
    }

    Consultation *head = NULL, *tail = NULL;
    char buf[2048];

    // 跳过标题行
    fgets(buf, sizeof(buf), fp);

    while (fgets(buf, sizeof(buf), fp)) {
        buf[strcspn(buf, "\n\r")] = '\0';
        if (strlen(buf) == 0) continue;

        Consultation* c = (Consultation*)malloc(sizeof(Consultation));
        if (!c) {
            printf("  【问诊】节点创建失败\n");
            continue;
        }
        
        memset(c, 0, sizeof(Consultation));

        // 专门适配你带空格的时间字段
        char date[20], time[20];
        int ret = sscanf(buf,
            "%d %d %d %d %s %d %s %s %s %s %s %d %s %s %d",
            &c->consult_id,
            &c->reg_id,
            &c->patient_id,
            &c->doctor_id,
            c->doctor_name,
            &c->dept_id,
            date,
            time,
            c->symptom,
            c->diagnosis,
            c->advice,
            &c->need_check,
            c->check_item,
            c->check_result,
            &c->status
        );

        // 拼接完整就诊时间
        sprintf(c->consult_time, "%s %s", date, time);

        if (ret == 15) {
            c->next_global = NULL;
            c->next_doctor = NULL;
            c->next_patient = NULL;
            if (!head) {
                head = c;
                tail = c;
            } else {
                tail->next_global = c;
                tail = c;
            }
        } else {
            free(c);
        }
    }

    fclose(fp);
    printf("  【问诊】数据加载完成\n");
    return head;
}
// 绑定就诊记录（无报错静默版）
void bindConsultation(AppSystem *sys) {
    if (!sys) return;

    // ========== 第一步：清空原有绑定（避免重复绑定） ==========
    // 清空患者的就诊记录链表
    Patients *pat = sys->pat_head;
    while (pat) {
        pat->consult_list = NULL;
        pat = pat->next;
    }

    // 清空医生的就诊记录链表
    Doctor *doc = sys->doc_head;
    while (doc) {
        doc->consult_list = NULL;
        doc = doc->next;
    }

    // ========== 第二步：遍历所有就诊记录，绑定到医生+患者 ==========
    Consultation *con = sys->consult_head;
    while (con) {
        // 1. 绑定到患者
        pat = sys->pat_head;
        while (pat && pat->id != con->patient_id) pat = pat->next;
        if (pat) {
            con->next_patient = pat->consult_list;
            pat->consult_list = con;
        }

        // 2. 绑定到医生
        doc = sys->doc_head;
        while (doc && doc->id != con->doctor_id) doc = doc->next;
        if (doc) {
            con->next_doctor = doc->consult_list;
            doc->consult_list = con;
        }

        con = con->next_global;
    }
}

Examination* readExamination() {
    FILE* fp = fopen("txt/examination.txt", "r");
    if (!fp) {
        printf("  【检查记录】数据加载失败\n");
        return NULL;
    }

    char line[1024];
    // 跳过表头
    fgets(line, sizeof(line), fp);

    Examination* head = NULL;
	Examination* tail = NULL;  // 加尾指针，用于尾插
    while (fgets(line, sizeof(line), fp)) {
        Examination* exam = (Examination*)malloc(sizeof(Examination));
        if (!exam) {
            printf("  【检查记录】节点创建失败\n");
            continue;
        }
        
        memset(exam, 0, sizeof(Examination));

        // ====================== 【已修改】增加 create_time ======================
        sscanf(line, "%d %d %d %d %d %d %s %s %s %s %f %d",
            &exam->exam_id,
            &exam->consult_id,
            &exam->reg_id,
            &exam->patient_id,
            &exam->doctor_id,
            &exam->staff_id,
            exam->exam_type,
            exam->create_time,    // 新增：创造时间
            exam->exam_time,      // 原有：检查时间
            exam->exam_result,
            &exam->exam_fee,
            &exam->status
        );

        // 【尾插法：保证正序 1→2→3...】
        // ======================
        exam->next_global = NULL;
        if (!head) {
            head = exam;
            tail = exam;
        } else {
            tail->next_global = exam;
            tail = exam;
        }
    }

    fclose(fp);
    printf("  【检查记录】数据加载完成\n");
    return head;
}
// 绑定检查记录：患者、医生、医务人员（静默处理，删除数据不报错）
void bindExamination(AppSystem *sys) {
    if (!sys) return;

    // 清空所有患者的检查链表
    Patients* pat = sys->pat_head;
    while (pat) {
        pat->exam_list = NULL;
        pat = pat->next;
    }

    // 清空所有医生的检查链表
    Doctor* doc = sys->doc_head;
    while (doc) {
        doc->exam_list = NULL;
        doc = doc->next;
    }

    // 清空所有医务人员的检查链表
    MedicalStaff* staff = sys->staff_head;
    while (staff) {
        staff->exam_list = NULL;
        staff = staff->next;
    }

    // 遍历所有检查单，进行绑定
    Examination* exam = sys->exam_head;
    while (exam) {
        // 绑定患者
        pat = sys->pat_head;
        while (pat && pat->id != exam->patient_id) {
            pat = pat->next;
        }
        if (pat) {
            exam->next_patient = pat->exam_list;
            pat->exam_list = exam;
        }

        // 绑定医生（ID>0 才绑定）
        if (exam->doctor_id > 0) {
            doc = sys->doc_head;
            while (doc && doc->id != exam->doctor_id) {
                doc = doc->next;
            }
            if (doc) {
                exam->next_doctor = doc->exam_list;
                doc->exam_list = exam;
            }
        }

        // 绑定医务人员（ID≠0 才绑定）
        if (exam->staff_id != 0) {
            staff = sys->staff_head;
            while (staff && staff->id != exam->staff_id) {
                staff = staff->next;
            }
            if (staff) {
                exam->next_staff = staff->exam_list;
                staff->exam_list = exam;
            }
        }

        // 下一条检查记录
        exam = exam->next_global;
    }
}
// 加载系统配置
void loadSysConfig() {
    FILE* fp = fopen("txt/sysconfig.txt", "r");
    if (!fp) {
        // 文件不存在就用默认值
        MAX_APPOINT_DAYS = 3;
        MEDICINE_WARNING_THRESHOLD = 10;
        return;
    }
    fscanf(fp, "MAX_APPOINT_DAYS=%d\n", &MAX_APPOINT_DAYS);
    fscanf(fp, "MEDICINE_WARNING_THRESHOLD=%d", &MEDICINE_WARNING_THRESHOLD);
    fclose(fp);
}

// 保存系统配置
void saveSysConfig() {
    FILE* fp = fopen("txt/sysconfig.txt", "w");
    if (!fp) return;
    fprintf(fp, "MAX_APPOINT_DAYS=%d\n", MAX_APPOINT_DAYS);
    fprintf(fp, "MEDICINE_WARNING_THRESHOLD=%d\n", MEDICINE_WARNING_THRESHOLD);
    fclose(fp);
}
// 加载 stock_log.txt
void loadStockLog(AppSystem *sys) {
    if (!sys) return;
    sys->stock_log_head = NULL;
    FILE *fp = fopen("txt/stock_log.txt", "r");
    if (!fp) return;

    char buf[1024];
    // 跳过表头
    fgets(buf, sizeof(buf), fp);

    StockLog *tail = NULL;
    while (fgets(buf, sizeof(buf), fp)) {
        StockLog *log = (StockLog*)malloc(sizeof(StockLog));
        log->next = NULL;

        sscanf(buf, "%[^ ] %[^ ] %d %s %s %d %f %f %d %s",
            log->time,
            log->time + 11, // 把时间拼回去
            &log->med_id,
            log->type,
            log->business,
            &log->quantity,
            &log->price,
            &log->money,
            &log->oper_id,
            log->batch);

        // 拼接完整时间 2026-03-28 09:15:22
        char fullTime[30];
        sprintf(fullTime, "%s %s", log->time, log->time + 11);
        strcpy(log->time, fullTime);

        if (!sys->stock_log_head) {
            sys->stock_log_head = log;
        } else {
            tail->next = log;
        }
        tail = log;
    }
    fclose(fp);
}
 
void savePatients(Patients* head)
{
    FILE *fp = fopen("txt/patients.txt", "w");
    if (!fp) {
        printf("  【患者】写入 txt/patients.txt 失败！\n");
        return;
    }
 
    // 写表头，与原始文件保持一致
    fprintf(fp, "编号 姓名 性别 年龄 电话 身份证 密码\n");
 
    // 遍历链表，格式与 readPatient() 中 sscanf 完全对应：
    //   ID 姓名 性别 年龄 电话 身份证 密码
    Patients *p = head;
    while (p != NULL) {
        fprintf(fp, "%d %s %s %d %s %s %s\n",
                p->id,
                p->name,
                p->gender,
                p->age,
                p->phone,
                p->idCard,
                p->password);
        p = p->next;
    }
 
    fclose(fp);
}

void saveRegistration(Registration* head) {
    FILE* fp = fopen("txt/registration.txt", "w");
    if (!fp) {
        printf("  【挂号】保存失败\n");
        return;
    }
    // 表头必须和你原来的txt完全一致
    fprintf(fp, "挂号ID 患者编号 科室编号 医生工号 医生姓名 挂号时间 时段 挂号费 状态 挂号模式\n");

    Registration* reg = head;
    while (reg) {
        fprintf(fp, "%d %d %d %d %s %s %d %.1f %d %d\n",
            reg->reg_id,
            reg->patient_id,
            reg->dept_id,
            reg->doctor_id,
            reg->doctor_name,
            reg->reg_time,
            reg->time_slot,
            reg->reg_fee,
            reg->status,
            reg->reg_mode
        );
        reg = reg->next_global;
    }
    fclose(fp);
}

void saveConsultation(Consultation* head) {
    FILE* fp = fopen("txt/consultation.txt", "w");
    if (!fp) {
        printf("  【问诊】保存失败\n");
        return;
    }
    fprintf(fp, "consult_id reg_id patient_id doctor_id doctor_name dept_id consult_time symptom diagnosis advice need_check check_item check_result status\n");

    Consultation* c = head;
    while (c) {
        char date[20] = {0}, time[20] = {0};
        sscanf(c->consult_time, "%s %s", date, time);
        
        fprintf(fp, "%d %d %d %d %s %d %s %s %s %s %s %d %s %s %d\n",
            c->consult_id,
            c->reg_id,
            c->patient_id,
            c->doctor_id,
            c->doctor_name,
            c->dept_id,
            date,
            time,
            c->symptom,
            c->diagnosis,
            c->advice,
            c->need_check,
            c->check_item,
            c->check_result,
            c->status
        );
        c = c->next_global;
    }
    fclose(fp);
}

void saveExamination(Examination* head) {
    FILE* fp = fopen("txt/examination.txt", "w");
    if (!fp) {
        printf("  【检查】保存失败\n");
        return;
    }
    // ====================== 【已修改】新表头 ======================
    fprintf(fp, "检查ID 就诊ID 挂号ID 患者ID 医生ID 医务人员ID 检查类型 创造时间 检查时间 检查结果 检查费用 状态\n");

    Examination* e = head;
    while (e) {
        // ====================== 【已修改】增加 create_time 输出 ======================
        fprintf(fp, "%d %d %d %d %d %d %s %s %s %s %.1f %d\n",
            e->exam_id,
            e->consult_id,
            e->reg_id,
            e->patient_id,
            e->doctor_id,
            e->staff_id,
            e->exam_type,
            e->create_time,   // 新增：创造时间
            e->exam_time,     // 原有：检查时间
            e->exam_result,
            e->exam_fee,
            e->status
        );
        e = e->next_global;
    }
    fclose(fp);
}

void saveHospitalization(Hospitalization* head) {
    FILE* fp = fopen("txt/hospitalization.txt", "w");
    if (!fp) {
        printf("  【住院】保存失败\n");
        return;
    }
    fprintf(fp, "住院ID 问诊ID 患者ID 医生ID 医务人员ID 科室ID 入院时间 出院时间 病房号 床位号 住院费用 状态\n");

    Hospitalization* h = head;
    while (h) {
        fprintf(fp, "%d %d %d %d %d %d %s %s %s %s %.1f %d\n",
            h->hosp_id,
            h->consult_id,
            h->patient_id,
            h->doctor_id,
            h->staff_id,
            h->dept_id,
            h->in_time,
            h->out_time,
            h->room_no,
            h->bed_no,
            h->hosp_fee,
            h->status
        );
        h = h->next_global;
    }
    fclose(fp);
}
// ===================== 【系统全部内存释放】 =====================
void freeBed(Bed *head) {
    Bed *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freeWard(Ward *head) {
    Ward *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freeLeave(Leave *head) {
    Leave *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freeDoctor(Doctor *head) {
    Doctor *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freePatients(Patients *head) {
    Patients *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freeRegistration(Registration *head) {
    Registration *p;
    while (head != NULL) {
        p = head;
        head = head->next_global;
        free(p);
    }
}

void freeConsultation(Consultation *head) {
    Consultation *p;
    while (head != NULL) {
        p = head;
        head = head->next_global;
        free(p);
    }
}

void freeExamination(Examination *head) {
    Examination *p;
    while (head != NULL) {
        p = head;
        head = head->next_global;
        free(p);
    }
}

void freeHospitalization(Hospitalization *head) {
    Hospitalization *p;
    while (head != NULL) {
        p = head;
        head = head->next_global;
        free(p);
    }
}

void freeDrugOrder(DrugOrder *head) {
    DrugOrder *p;
    while (head != NULL) {
        p = head;
        head = head->next_global;
        free(p);
    }
}

void freeDrugItem(DrugItem *head) {
    DrugItem *p;
    while (head != NULL) {
        p = head;
        head = head->next_global;
        free(p);
    }
}

void freeMedicine(Medicine *head) {
    Medicine *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freeDepartment(Department *head) {
    Department *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freeMedicalStaff(MedicalStaff *head) {
    MedicalStaff *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freeAdmin(Admin *head) {
    Admin *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freeCheckItem(CheckItem *head) {
    CheckItem *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

void freeStockLog(StockLog *head) {
    StockLog *p;
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

// 一次性释放所有
void freeAllSystem(AppSystem *sys) {
    if (!sys) return;

    freeBed(sys->bed_head);
    freeWard(sys->ward_head);
    freeLeave(sys->leave_head);
    freeDoctor(sys->doc_head);
    freePatients(sys->pat_head);
    freeRegistration(sys->reg_head);
    freeConsultation(sys->consult_head);
    freeExamination(sys->exam_head);
    freeHospitalization(sys->hosp_head);
    freeDrugOrder(sys->order_head);
    freeDrugItem(sys->item_head);
    freeMedicine(sys->med_head);
    freeDepartment(sys->dept_head);
    freeMedicalStaff(sys->staff_head);
    freeAdmin(sys->admin_head);
    freeCheckItem(sys->check_item_head);
    freeStockLog(sys->stock_log_head);
}


