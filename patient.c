#include "patient.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"
#include "tool.h"
#include <ctype.h> 
// 读取患者文件
Patients* readPatient() {
    FILE* fp = fopen("txt/patients.txt", "r");
    if (!fp) {
        printf("  【患者】数据加载失败\n");
        return NULL;
    }

    Patients* head = NULL, * tail = NULL;
    char buf[1024];
    fgets(buf, sizeof(buf), fp);

    while (fgets(buf, sizeof(buf), fp)) {
        Patients* node = (Patients*)calloc(1, sizeof(Patients));
        if (!node) {
            printf("  【患者】节点创建失败\n");
            break;
        }

        int ret = sscanf(buf, "%d %19s %5s %d %19s %19s %6s",
            &node->id, node->name, node->gender, &node->age,
            node->phone, node->idCard, node->password);

        if (ret < 7) { free(node); continue; }

        node->reg_list = NULL;
        node->consult_list = NULL;
        node->exam_list = NULL;
        node->hosp_list = NULL;
        node->order_list = NULL;
        node->next = NULL;

        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }
    fclose(fp);
    printf("  【患者】数据加载完成\n");
    return head;
}

// 患者登录
Patients* patientLogin(Patients* pat_head) {
    if (!pat_head) { printf("暂无患者数据！\n"); return NULL; }

    char phone[20], pwd[7];
    printf("\n=============================================\n");
    printf("||               患者登录                  ||\n");
    printf("=============================================\n");
    while (1) {
        printf("手机号：");
        scanf("%19s", phone);
        if (strlen(phone) > 11) {

            printf("手机号不能超过11位！\n");
            while (getchar() != '\n');
            continue;
        }
        break;
    }
    while (1) {
        printf("密码：");
        scanf("%19s", pwd);
        if (strlen(pwd) > 6) {

            printf("密码不能超过6位！\n");
            while (getchar() != '\n');
            continue;
        }
        break;
    }

    Patients* p = pat_head;
    while (p) {
        if (strcmp(p->phone, phone) == 0 && strcmp(p->password, pwd) == 0) {
            printf("登录成功！欢迎 %s\n", p->name);
            while (getchar() != '\n');
            system("pause");
            return p;
        }
        p = p->next;
    }
    printf("账号或密码错误\n");
    while (getchar() != '\n');
    //system("pause");
    return NULL;
}

// 辅助：判断是否纯数字
static int isAllDigit(const char* str) {
    if (!str || *str == '\0') return 0;
    while (*str) {
        if (!isdigit((unsigned char)*str)) return 0;
        str++;
    }
    return 1;
}

// 患者注册
Patients* patientRegister(Patients** pat_head) {
    Patients* new_pat = (Patients*)malloc(sizeof(Patients));
    if (!new_pat) return NULL;

    system("cls");
    printf("\n=============================================\n");
    printf("||               患者注册                  ||\n");
    printf("=============================================\n");

    int max_id = 0;
    Patients* p = *pat_head;
    while (p) {
        if (p->id > max_id) max_id = p->id;
        p = p->next;
    }
    new_pat->id = max_id + 1;

    //姓名 
    printf("请输入姓名：");
    scanf("%49s", new_pat->name);
    //性别 
    while (1) {
        printf("请输入性别（男/女）：");
        scanf("%5s", new_pat->gender);
        if (strcmp(new_pat->gender, "男") == 0 || strcmp(new_pat->gender, "女") == 0) {
            break;
        }
        else {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("输入错误！只能输入 男 或 女！\n");
        }
    }
    //年龄 0~120
    while (1) {
        printf("请输入年龄：");
        new_pat->age = putin_int_retry();
        if (new_pat->age >= 0 && new_pat->age <= 120) break;
        system("cls");
        printf("=============================================\n");
        printf("||               患者注册                  ||\n");
        printf("=============================================\n");
        printf("姓名：%s\n", new_pat->name);
        printf("性别：%s\n", new_pat->gender);
        printf("年龄必须在 0~120 之间！\n");
    }
    //电话 11位 
    while (1) {
        printf("请输入电话：");
        scanf("%19s", new_pat->phone);

        if (strlen(new_pat->phone) != 11) {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("性别：%s\n", new_pat->gender);
            printf("年龄：%d\n", new_pat->age);
            printf("手机号必须是11位！\n");
            continue;
        }
        if (!isAllDigit(new_pat->phone)) {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("性别：%s\n", new_pat->gender);
            printf("年龄：%d\n", new_pat->age);
            printf("手机号必须全是数字！\n");
            continue;
        }

        // 判断手机号是否重复
        int phoneExist = 0;
        p = *pat_head;
        while (p) {
            if (strcmp(p->phone, new_pat->phone) == 0) {
                phoneExist = 1;
                break;
            }
            p = p->next;
        }
        if (phoneExist) {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("性别：%s\n", new_pat->gender);
            printf("年龄：%d\n", new_pat->age);
            printf("该手机号已被注册！请换一个手机号！\n");
            continue;
        }
        break;
    }
    //身份证号 18位 
    while (1) {
        printf("请输入身份证号：");
        scanf("%19s", new_pat->idCard);

        // 1. 先判断长度（不是18位直接报错，包含过长/过短）
        if (strlen(new_pat->idCard) != 18) {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("性别：%s\n", new_pat->gender);
            printf("年龄：%d\n", new_pat->age);
            printf("手机号：%s\n", new_pat->phone);
            printf("身份证号必须是18位！（过长或过短都不行）\n");
            continue;
        }

        // 2. 长度是18位 → 再检查格式
        int idValid = 1;
        int i;
        // 前17位必须是数字
        for (i = 0; i < 17; i++) {
            if (!isdigit((unsigned char)new_pat->idCard[i])) {
                idValid = 0;
                break;
            }
        }
        // 最后一位：数字或大写X
        char last = new_pat->idCard[17];
        if (!isdigit((unsigned char)last) && last != 'X') {
            idValid = 0;
        }

        // 3. 格式不对才报错
        if (!idValid) {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("性别：%s\n", new_pat->gender);
            printf("年龄：%d\n", new_pat->age);
            printf("手机号：%s\n", new_pat->phone);
            printf("身份证格式错误！前17位为数字，最后一位只能是数字或者大写X！\n");
            continue;
        }

        // 4. 都对了 → 再检查是否已存在
        int idExist = 0;
        Patients* p = *pat_head;
        while (p) {
            if (strcmp(p->idCard, new_pat->idCard) == 0) {
                idExist = 1;
                break;
            }
            p = p->next;
        }
        if (idExist) {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("性别：%s\n", new_pat->gender);
            printf("年龄：%d\n", new_pat->age);
            printf("手机号：%s\n", new_pat->phone);
            printf("该身份证已被注册！\n");
            continue;
        }

        // 全部通过
        break;
    }

    //密码 
    char pwd[20];
    while (1) {
        printf("请设置6位数字密码：");
        scanf("%19s", pwd);

        if (strlen(pwd) > 6) {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("性别：%s\n", new_pat->gender);
            printf("年龄：%d\n", new_pat->age);
            printf("手机号：%s\n", new_pat->phone);
            printf("身份证：%s\n", new_pat->idCard);
            printf("密码不能超过6位！请重新输入！\n");
            while (getchar() != '\n');
            continue;
        }
        if (strlen(pwd) < 6) {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("性别：%s\n", new_pat->gender);
            printf("年龄：%d\n", new_pat->age);
            printf("手机号：%s\n", new_pat->phone);
            printf("身份证：%s\n", new_pat->idCard);
            printf("密码必须是6位！请重新输入！\n");
            continue;
        }
        if (!isAllDigit(pwd)) {
            system("cls");
            printf("=============================================\n");
            printf("||               患者注册                  ||\n");
            printf("=============================================\n");
            printf("姓名：%s\n", new_pat->name);
            printf("性别：%s\n", new_pat->gender);
            printf("年龄：%d\n", new_pat->age);
            printf("手机号：%s\n", new_pat->phone);
            printf("身份证：%s\n", new_pat->idCard);
            printf("密码必须是纯数字！\n");
            continue;
        }

        strcpy(new_pat->password, pwd);
        break;
    }


    new_pat->reg_list = NULL;
    new_pat->consult_list = NULL;
    new_pat->exam_list = NULL;
    new_pat->hosp_list = NULL;
    new_pat->next = NULL;

    if (!*pat_head) {
        *pat_head = new_pat;
    }
    else {
        p = *pat_head;
        while (p->next) p = p->next;
        p->next = new_pat;
    }
    savePatients(*pat_head);

    printf("\n=============================================\n");
    printf("||               注册成功！                ||\n");
    printf("||=========================================||\n");
    printf("||  你的ID  ：%-28d||\n", new_pat->id);
    printf("||  手机号  ：%-28s||\n", new_pat->phone);
    printf("||  （手机号可用于登录）                   ||\n");
    printf("=============================================\n");
    printf("\n注册成功！你的ID：%d，手机号：%s，可用于登录\n", new_pat->id, new_pat->phone);
    system("pause");
    while (getchar() != '\n');
    return new_pat;
}

// 患者查看挂号
void patientShowMyReg(Patients* self) {
    system("cls");
    printf("=======================================================================================\n");
    printf("||                            患者 %-8s 的挂号记录                               ||\n", self->name);
    printf("||===================================================================================||\n");
    printf("|| 挂号ID | 科室ID | 医生姓名 |       挂号时间      | 时段 | 费用  |  状态  | 模式   ||\n");
    printf("||--------|--------|----------|---------------------|------|-------|--------|--------||\n");

    Registration* reg = self->reg_list;
    if (reg == NULL) {
        printf("||                                 暂无挂号记录                                    ||\n");
    }
    else {
        while (reg != NULL) {
            char* slot = (reg->time_slot >= 1 && reg->time_slot <= 3) ? "上午" : "下午";
            char* status = (reg->status == 1) ? "待就诊" : "已就诊";

            // 模式逻辑：0是预约，1是现场，2是急诊
            char* mode;
            if (reg->reg_mode == 0) mode = "预约";
            else if (reg->reg_mode == 1) mode = "现场";
            else if (reg->reg_mode == 2) mode = "急诊";
            else mode = "其他";

            // 使用精确的中文字符宽度对齐打印
            printf("|| %-6d | %-6d | %-8s | %-16s | %s | %-5.1f | %s | %s   ||\n",
                reg->reg_id, reg->dept_id, reg->doctor_name, reg->reg_time,
                slot, reg->reg_fee, status, mode);
            reg = reg->next_patient;
        }
    }
    printf("=======================================================================================\n");
    system("pause");
}

// 带【智能推荐医生】的挂号功能（历史次数 + 职称）
void patientAddReg(AppSystem* sys, Patients* self) {
    system("cls");
    printf("=============================================\n");
    printf("||               挂号中心                  ||\n");
    printf("=============================================\n");

    // 1. 选择挂号模式
    int reg_mode; // 0:预约, 1:现场, 2:急诊
    printf("请选择挂号方式 (输入 0 返回上级)：\n");
    printf("  1. 预约挂号 (可选未来 %d 天)\n", MAX_APPOINT_DAYS);
    printf("  2. 现场挂号 \n");
    printf("  3. 急诊挂号 \n");
    printf("请选择：");
    while (1) {
        int input = putin_int_retry();
        if (input == 0) return;
        if (input >= 1 && input <= 3) {
            reg_mode = input - 1;
            break;
        }
        printf("输入错误，请重新选择(1-3)：");
    }

    Department* dept = NULL;
    int choose_dept = -1;

    // 2. 选择科室
    if (reg_mode == 2) {
        // 急诊模式：固定指向 13号急诊科 
        choose_dept = 13;
        dept = sys->dept_head;
        while (dept && dept->dept_id != choose_dept) dept = dept->next;
        if (!dept) {
            printf("系统错误：未在数据中找到13号急诊科，请检查departments.txt！\n");
            system("pause"); return;
        }
        printf("\n[急诊通道] 目标科室：13. %s\n", dept->dept_name);
    }
    else {
        // 预约/现场模式：手动选科室
        printf("\n可用科室列表：\n");
        Department* temp_d = sys->dept_head;
        while (temp_d) {
            printf("  %d. %s\n", temp_d->dept_id, temp_d->dept_name);
            temp_d = temp_d->next;
        }
        while (1) {
            printf("\n请选择科室编号 (输入 0 返回)：");
            choose_dept = putin_int_retry();
            if (choose_dept == 0) return;
            dept = sys->dept_head;
            while (dept && dept->dept_id != choose_dept) dept = dept->next;
            if (dept) break;
            printf("科室不存在，请重新输入！");
        }
    }

    // 3. 时间处理逻辑
    int add_day = 0;
    int time_choice = 0;
    int target_hour = 0;
    int target_min = 0;
    DateTime now = sys->current_time;
    char appoint_time[30];

    if (reg_mode == 2) {
        // 急诊挂号：直接获取当前系统时间
        add_day = 0;
        target_hour = now.hour;
        target_min = now.min;
        time_choice = 9; // 标记为急诊特殊时段
        sprintf(appoint_time, "%04d-%02d-%02d_%02d:%02d:00",
            now.year, now.month, now.day, target_hour, target_min);
        printf("[提示] 急诊挂号时间设定为当前时刻：%02d:%02d\n", target_hour, target_min);
    }
    else {
        // 预约/现场模式：自己选择时间
        // (1) 选日期
        if (reg_mode == 0) { // 预约模式
            while (1) {
                printf("\n--- 选择预约日期 (0返回) ---\n");
                int i;
                for (i = 0; i < MAX_APPOINT_DAYS; i++) {
                    printf("  %d. %04d-%02d-%02d %s\n", i + 1,
                        now.year, now.month, now.day + i, (i == 0 ? "(今天)" : ""));
                }
                printf("请选择序号：");
                int day_choice = putin_int_retry();
                if (day_choice == 0) return;
                if (day_choice >= 1 && day_choice <= MAX_APPOINT_DAYS) {
                    add_day = day_choice - 1;
                    break;
                }
                printf("输入不合法！\n");
            }
        }
        else {
            add_day = 0; // 现场挂号默认当天
        }

        // (2) 选时间段
        while (1) {
            printf("\n--- 选择就诊时间段 (0返回) ---\n");
            printf(" 1. 08:00-09:00    2. 09:00-10:00    3. 10:00-11:00\n");
            printf(" 4. 14:00-15:00    5. 15:00-16:00    6. 16:00-17:00\n");
            printf("请选择：");
            time_choice = putin_int_retry();
            if (time_choice == 0) return;
            if (time_choice < 1 || time_choice > 6) {
                printf("输入错误，请重新选择 1-6！\n");
                continue;
            }

            int hours[] = { 0, 8, 9, 10, 14, 15, 16 };
            int start_h = hours[time_choice];
            // 校验今天是否过期
            if (add_day == 0 && now.hour >= (start_h + 1)) {
                printf("【错误】当前时间为 %02d:%02d，该时段已过，请选之后的时段或挂急诊！\n", now.hour, now.min);
                continue;
            }
            target_hour = start_h;
            sprintf(appoint_time, "%04d-%02d-%02d_%02d:00:00",
                now.year, now.month, now.day + add_day, target_hour);
            break;
        }
    }
    // ==============================================
    //  【核心：智能推荐医生】历史次数 + 职称
    // ==============================================
    Doctor* valid_doc[50];  // 可用医生
    int     doc_count[50]; // 患者历史就诊次数
    int     valid_cnt = 0;

    Doctor* d = dept->doctor_list;
    while (d) {
        // 过滤：未请假 + 可接诊
        int is_leave = 0;
        Leave* l = d->leave_list;
        while (l) {
            if (strcmp(appoint_time, l->start_time) >= 0 && strcmp(appoint_time, l->end_time) <= 0) {
                is_leave = 1; break;
            }
            l = l->next;
        }

        if (!is_leave && d->state == 1) {
            // 统计患者【历史看诊次数】
            int cnt = 0;
            Consultation* c = sys->consult_head;
            while (c) {
                if (c->patient_id == self->id && c->doctor_id == d->id) cnt++;
                c = c->next_global;
            }

            valid_doc[valid_cnt] = d;
            doc_count[valid_cnt] = cnt;
            valid_cnt++;
        }
        d = d->next_dept;
    }

    // 排序：1.次数多 → 2.职称高
    int i, j;
    for (i = 0; i < valid_cnt; i++) {
        for (j = i + 1; j < valid_cnt; j++) {
            int swap = 0;
            if (doc_count[j] > doc_count[i]) swap = 1;
            else if (doc_count[j] == doc_count[i] && valid_doc[j]->title > valid_doc[i]->title) swap = 1;

            if (swap) {
                Doctor* td = valid_doc[i]; valid_doc[i] = valid_doc[j]; valid_doc[j] = td;
                int tc = doc_count[i]; doc_count[i] = doc_count[j]; doc_count[j] = tc;
            }
        }
    }

    if (valid_cnt == 0) {
        printf("\n该科室当前暂无医生出诊（医生可能请假或不在岗）！\n");
        system("pause"); return;
    }
    // 显示推荐结果
    // 5. 排序与展示
    if (reg_mode != 2) {
        // 预约/现场模式：按历史次数+职称排序
        int i;
        for (i = 0; i < valid_cnt; i++) {
            int j;
            for (j = i + 1; j < valid_cnt; j++) {
                int swap = 0;
                if (doc_count[j] > doc_count[i]) swap = 1;
                else if (doc_count[j] == doc_count[i] && valid_doc[j]->title > valid_doc[i]->title) swap = 1;
                if (swap) {
                    Doctor* td = valid_doc[i]; valid_doc[i] = valid_doc[j]; valid_doc[j] = td;
                    int tc = doc_count[i]; doc_count[i] = doc_count[j]; doc_count[j] = tc;
                }
            }
        }
        printf("\n--- 智能推荐医生（按历史次数+职称） ---\n");
    }
    else {
        printf("\n--- 急诊科医生名单（直接展示） ---\n");
    }

    for (i = 0; i < valid_cnt; i++) {
        if (reg_mode != 2) {
            printf(" [%d] %-8s | 历史就诊:%d次 | 挂号费:%d | 专长:%s\n",
                valid_doc[i]->id, valid_doc[i]->name, doc_count[i], valid_doc[i]->fee, valid_doc[i]->major);
        }
        else {
            printf(" [%d] %-8s | 职称:%d | 挂号费:%d | 专长:%s\n",
                valid_doc[i]->id, valid_doc[i]->name, valid_doc[i]->title, valid_doc[i]->fee, valid_doc[i]->major);
        }
    }

    // 6. 选择医生
    int choose_doc;
    Doctor* sel_doc = NULL;
    while (1) {
        printf("\n请选择医生工号 (输入 0 返回)：");
        choose_doc = putin_int_retry();
        if (choose_doc == 0) return;
        int i;
        for (i = 0; i < valid_cnt; i++) {
            if (valid_doc[i]->id == choose_doc) {
                sel_doc = valid_doc[i]; break;
            }
        }
        if (sel_doc) break;
        printf("医生工号不存在或不可用，请重新输入！\n");
    }

    // 6. 创建挂号单
    Registration* new_reg = (Registration*)malloc(sizeof(Registration));
    memset(new_reg, 0, sizeof(Registration));

    int max_id = 0;
    Registration* tr = sys->reg_head;
    while (tr) {
        if (tr->reg_id > max_id) max_id = tr->reg_id;
        tr = tr->next_global;
    }
    new_reg->reg_mode = reg_mode;
    new_reg->reg_id = max_id + 1;
    new_reg->patient_id = self->id;
    new_reg->dept_id = choose_dept;
    new_reg->doctor_id = sel_doc->id;
    strcpy(new_reg->doctor_name, sel_doc->name);
    strcpy(new_reg->reg_time, appoint_time);
    new_reg->time_slot = time_choice;
    new_reg->reg_fee = (float)sel_doc->fee;
    new_reg->status = 1;

    if (!sys->reg_head) sys->reg_head = new_reg;
    else {
        tr = sys->reg_head;
        while (tr->next_global) tr = tr->next_global;
        tr->next_global = new_reg;
    }

    bindRegistration(sys);
    saveRegistration(sys->reg_head);

    printf("\n=============================================\n");
    printf("||               挂号成功！                ||\n");
    printf("||=========================================||\n");
    printf("||  挂号ID  ：%-28d ||\n", new_reg->reg_id);
    printf("||  模式    ：%-28s ||\n", (reg_mode == 1 ? "现场挂号" : (reg_mode == 2 ? "急诊挂号" : "预约挂号")));
    printf("||  医生    ：%-28s ||\n", sel_doc->name);
    printf("||  预约时间：%-28s ||\n", appoint_time);
    printf("||  挂号费  ：%-24.1f元   ||\n", new_reg->reg_fee);
    printf("=============================================\n");
    system("pause");
}


void patientShowMyRecords(Patients* self, AppSystem* sys) {
    if (!self) return;

    int choice;
    while (1) {
        system("cls");
        printf("=============================================\n");
        printf("||             我的医疗记录                ||\n");
        printf("||=========================================||\n");
        printf("||           1. 查看挂号记录               ||\n");
        printf("||           2. 查看问诊记录               ||\n");
        printf("||           3. 查看检查记录               ||\n");
        printf("||           4. 查看住院记录               ||\n");
        printf("||           0. 返回上一级                 ||\n");
        printf("=============================================\n");
        printf("请选择：");
        choice = putin_int_retry();

        if (choice == 0) break;

        switch (choice) {
        case 1:
            patientShowMyReg(self);  // 查看挂号
            break;
        case 2:
            patientShowMyConsult(self);
            break;
        case 3:
            patientShowMyExam(self);
            break;
        case 4:
            patientShowMyHosp(self);
            break;
        default:
            printf("无效选项！\n");
            system("pause");
        }
    }
}

void patientShowMyConsult(Patients* self) {
    system("cls");
    // 顶部边框：由于增加了诊断宽度，总长度适当延长
    printf("==================================================================================================================\n");
    printf("||                                            患者 %-8s 的问诊记录                                          ||\n", self->name);
    printf("||==============================================================================================================||\n");

    // 表头：ID(6) + 姓名(10) + 时间(18) + 症状(14) + 诊断(20) + 医嘱(14) + 状态(10)
    // 注意：这里的诊断改成了 %-20s
    printf("|| %-6s | %-10s | %-20s | %-14s | %-20s | %-14s | %-6s ||\n",
        "ID", "医生姓名", "就诊时间", "症状", "诊断", "医嘱", "状态");
    printf("||--------|------------|----------------------|----------------|----------------------|----------------|--------||\n");

    Consultation* c = self->consult_list;
    int count = 0;

    while (c) {
        count++;
        // 状态转换逻辑
        const char* status_str = (c->status == 1 ? "已完成" : (c->status == 2 ? "待检查" : "待就诊"));

        // 打印行内容
        // 这里的诊断字段对应 c->diagnosis，使用了 %-20s
        printf("|| %-6d | %-10s | %-20s | %-14s | %-20s | %-14s | %-6s ||\n",
            c->consult_id,
            c->doctor_name,
            c->consult_time,
            c->symptom,
            c->diagnosis,  // 诊断字段
            c->advice,
            status_str
        );

        c = c->next_patient;
    }

    if (count == 0) {
        printf("||                                              暂无问诊记录                                                    ||\n");
    }
    else {
        printf("||--------------------------------------------------------------------------------------------------------------||\n");
        printf("||                                                共 %2d 条问诊记录                                              ||\n", count);
    }

    // 底部边框同步延长
    printf("==================================================================================================================\n");
    system("pause");
}


// 患者查看自己的住院记录
void patientShowMyHosp(Patients* self) {
    system("cls");
    printf("=====================================================\n");
    printf("||                 我 的 住 院 记 录               ||\n");
    printf("||=================================================||\n");

    if (self->hosp_list == NULL) {
        printf("||              >> 您暂无任何住院记录 <<           ||\n");
    }
    else {
        Hospitalization* h = self->hosp_list;
        while (h != NULL) {
            char* statusStr = (h->status == 1) ? "待办理" : (h->status == 2 ? "住院中" : "已出院");

            // 每一行都严格控制在 53 列宽，左右都有 ||
            printf("||  住院编号  : %-34d ||\n", h->hosp_id);
            printf("||  所属科室ID: %-34d ||\n", h->dept_id);
            printf("||  主治医生ID: %-34d ||\n", h->doctor_id);
            printf("||  负责护士ID: %-34d ||\n", h->staff_id);
            printf("||  入院时间  : %-34s ||\n", h->in_time);
            printf("||  出院时间  : %-34s ||\n", h->out_time);
            printf("||  病房/床位 : %-13s / %-14s     ||\n", h->room_no, h->bed_no);
            printf("||  住院费用  : %-30.1f 元  ||\n", h->hosp_fee);
            printf("||  当前状态  : %-34s ||\n", statusStr);
            printf("||-------------------------------------------------||\n");

            h = h->next_patient;
        }
    }
    printf("=====================================================\n");
    system("pause");
}
// ===================== 患者菜单 =====================
void patientMenu(Patients* self, AppSystem* sys) {
    if (!self) return;
    int choice;
    while (1) {
        system("cls");
        printf("==============================================\n");
        printf("||               患者菜单                   ||\n");
        printf("||==========================================||\n");
        printf("||  欢迎你：%-31s ||\n", self->name);
        printf("||==========================================||\n");
        printf("||           1. 个人信息                    ||\n");
        printf("||           2. 我要挂号                    ||\n");
        printf("||           3. 查看医疗记录                ||\n");
        printf("||           4. 查看发药记录                ||\n");
        printf("||           5. 修改登录密码                ||\n");
        printf("||           0. 退出                        ||\n");
        printf("==============================================\n");
        printf("请选择：");
        choice = putin_int_retry();

        switch (choice) {
        case 1:
            printf("\nID：%d\n姓名：%s\n性别：%s\n年龄：%d\n电话：%s\n",
                self->id, self->name, self->gender, self->age, self->phone);
            system("pause"); break;
        case 2:
            patientAddReg(sys, self);  // 预约挂号
            break;
        case 3:
            patientShowMyRecords(self, sys);
            break;
        case 4:
            patientShowMyDrugOrders(self, sys);
            break;
        case 5:
	        patientUpdatePassword(self, sys->pat_head); // 调用修改密码函数
	        break;
        case 0:
            printf("退出登录！\n");
            return;
        default:
            printf("无效选项\n");
            system("pause");
        }
    }
}

// 患者入口
void patientEntry(Patients* pat_head, AppSystem* sys) {
    int choice;
    while (1) {
        system("cls");
        printf("=============================================\n");
        printf("||               患者中心                   ||\n");
        printf("||==========================================||\n");
        printf("||           1. 患者登录                    ||\n");
        printf("||           2. 新患者注册                  ||\n");
        printf("||           0. 返回主菜单                  ||\n");
        printf("=============================================\n");
        printf("请选择：");
        choice = putin_int_retry();

        switch (choice) {
        case 1:
        {
            system("cls");
            Patients* self = patientLogin(pat_head);
            if (self) {
                patientMenu(self, sys);
            }
            else {
                system("pause");
            }
        }
        break;
        case 2:
            patientRegister(&pat_head);
            break;
        case 0:
            printf("返回主菜单！\n");
            system("cls");
            return;
        default:
            printf("无效选项\n");
            system("pause");
            system("cls");
        }
    }
}
void patientShowMyExam(Patients* self) {
    system("cls");
    printf("=================================================================================================\n");
    printf("||                                    患者%-8s的检查记录                                   ||\n", self->name);
    printf("=================================================================================================\n");
    printf("|| 检查ID  | 检查类型       | 检查时间          | 检查结果         | 费用    | 状态            ||\n");
    printf("=================================================================================================\n");

    Examination* e = self->exam_list;
    int count = 0;

    while (e) {
        count++;
        char status_str[20];
        if (e->status == 0) strcpy(status_str, "待检查");
        else if (e->status == 1) strcpy(status_str, "已完成");
        else strcpy(status_str, "已取消");

        printf("|| %-8d | %-14s | %-17s | %-16s | %-7.1f | %-12s ||\n",
            e->exam_id,
            e->exam_type,
            e->exam_time,
            e->exam_result,
            e->exam_fee,
            status_str
        );

        e = e->next_patient;
    }

    if (count == 0) {
        printf("||                                        暂无检查记录！                                       ||\n");
    }

    printf("=================================================================================================\n");
    system("pause");
}
//查看药 
void patientShowMyDrugOrders(Patients* self, AppSystem* sys)
{
    system("cls");
    // 总宽 79 字符
    printf("===============================================================================\n");
    printf("||                              患者药品处方记录                             ||\n");
    printf("===============================================================================\n");

    DrugOrder* order = self->order_list;
    int count = 0;

    while (order != NULL)
    {
        count++;
        const char* statusStr = (order->status == 0 ? "待发药" : (order->status == 1 ? "已发药" : "已取消"));

        // 1. 药单头部：严格控制总宽度
        printf("|| 药单ID：%-4d | 开单时间：%-18s | 状态：%-10s            ||\n",
            order->do_id, order->create_time, statusStr);
        printf("||---------------------------------------------------------------------------||\n");

        // 2. 表头：统一使用竖杠
        printf("|| %-8s | %-24s | %-8s | %-10s | %-10s  ||\n",
            "药品ID", "药品名称", "数量", "单价", "小计");
        printf("||----------|--------------------------|----------|------------|-------------||\n");

        DrugItem* item = order->item_list;
        while (item != NULL)
        {
            Medicine* med = sys->med_head;
            while (med && med->med_id != item->med_id) {
                med = med->next;
            }

            char med_name[20] = "未知药品";
            float price = 0.0;
            if (med) {
                strcpy(med_name, med->common_name);
                price = med->sell_price;
            }
            float subtotal = price * item->quantity;

            // 3. 数据行：占位符宽度必须与表头完全一致
            printf("|| %-8d | %-24s | %-8d | %-10.2f | %-10.2f  ||\n",
                item->med_id,
                med_name,
                item->quantity,
                price,
                subtotal);

            item = item->next_order;
        }

        // 4. 底部连接线
        printf("||---------------------------------------------------------------------------||\n");
        order = order->next_patient;

        // 如果不是最后一个药单，空出一行，但保持边框，或者直接打印分割线
        if (order) printf("||                                                                           ||\n");
    }

    if (count == 0) {
        printf("||                            暂无处方药单记录！                             ||\n");
    }

    printf("===============================================================================\n");
    system("pause");
}

// 患者修改密码
void patientUpdatePassword(Patients* self, Patients* pat_head) {
    if (!self) return;

    char old_pwd[20], new_pwd1[20], new_pwd2[20];
    
    system("cls");
    printf("\n=============================================\n");
    printf("||               修改登录密码              ||\n");
    printf("=============================================\n");

    // 1. 验证原密码
    printf("请输入原密码：");
    scanf("%19s", old_pwd);
    if (strcmp(self->password, old_pwd) != 0) {
        printf("\n[错误] 原密码输入不正确，修改失败！\n");
        system("pause");
        return;
    }

    // 2. 输入新密码并校验格式
    while (1) {
        printf("\n请输入新密码 (6位纯数字)：");
        scanf("%19s", new_pwd1);
        printf("请再次输入新密码：");
        scanf("%19s", new_pwd2);

        // 一致性检查
        if (strcmp(new_pwd1, new_pwd2) != 0) {
            printf("[错误] 两次输入的新密码不一致，请重新输入！\n");
            continue;
        }

        // 格式检查：长度
        if (strlen(new_pwd1) != 6) {
            printf("[错误] 密码必须是6位！\n");
            continue;
        }

        // 格式检查：纯数字
        if (!isAllDigit(new_pwd1)) {
            printf("[错误] 密码必须全是数字！\n");
            continue;
        }

        // 检查新旧密码是否相同
        if (strcmp(old_pwd, new_pwd1) == 0) {
            printf("[提示] 新密码不能与原密码相同！\n");
            continue;
        }

        // 全部通过
        break;
    }

    // 3. 更新内存并保存文件
    strcpy(self->password, new_pwd1);
    savePatients(pat_head); // 同步到 txt

    printf("\n=============================================\n");
    printf("||         密码修改成功！请妥善保管        ||\n");
    printf("=============================================\n");
    system("pause");
}


