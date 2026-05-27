#include "doctor.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tool.h"

// ===================== 读取医生（纯读取，格式不改）=====================
Doctor* readDoctor() {
    FILE* fp = fopen("txt/doctors.txt", "r");
    if (!fp) {
        printf("  【医生】数据加载失败\n");
        return NULL;
    }

    Doctor *head = NULL, *tail = NULL;
    char buf[1024];
    fgets(buf, sizeof(buf), fp); // 跳过标题

    while (fgets(buf, sizeof(buf), fp)) {
        Doctor* node = (Doctor*)calloc(1, sizeof(Doctor));
        if (!node) {
            printf("  【医生】节点创建失败\n");
            break;
        }

        int ret = sscanf(buf, "%d %s %s %d %d %s %s %s %s %s %d %d %d",
            &node->id,
            node->name,
            node->gender,
            &node->title,
            &node->dept_id,
            node->account,
            node->password,
            node->phone,
            node->major,
            node->work_time,
            &node->fee,
            &node->max_accept,
            &node->state
        );

        if (ret < 13) {
            free(node);
            continue;
        }

        node->reg_list = NULL;
        node->consult_list = NULL;
        node->exam_list = NULL;
        node->hosp_list = NULL;
        node->order_list = NULL;
        node->leave_list = NULL;
        node->next = NULL;
        node->next_dept = NULL;

        if (!head)
            head = node;
        else
            tail->next = node;
        tail = node;
    }

    fclose(fp);
    printf("  【医生】数据加载完成\n");
    return head;
}

// 医生接诊：直接诊断 / 开检查（支持多检查单）→ 全部检查完成后补充诊断
void doctorTreatPatient(AppSystem *sys, Doctor *self) {
    Registration *reg;
    Consultation *c;
    int count;
    int treat_id;
    int choice;
    int select_id;
    CheckItem *ck, *sel;
    Examination *e;
    int hasExamAllDone;
    Consultation *new_con;
    Examination *new_exam;

    system("cls");
    printf("==============================================================\n");
    printf("||      医生 %-6s (工号:%-3d) 接诊管理                     ||\n", self->name, self->id);
    printf("==============================================================\n");

    // 获取当前时间
    DateTime now;
    getCurrentTime(&now);
    long long now_sec = (long long)now.year * 365 * 86400 + (long long)now.month * 30 * 86400 + (long long)now.day * 86400
                 + now.hour * 3600 + now.min * 60 + now.sec;

    printf("||  挂号ID | 患者ID   | 科室ID | 挂号时间            | 费用 ||\n");
    printf("||----------------------------------------------------------||\n");
    count = 0;

    // ===================== 有效挂号：当前时间 往前 1 小时内 =====================
    reg = self->reg_list;
    while (reg) {
        int show = 0;
        if (reg->status == 1 || reg->status == 2) {
            show = 1;
        }
        if (show) {
            int y, mon, d, h, m, s;
            sscanf(reg->reg_time, "%d-%d-%d_%d:%d:%d", &y, &mon, &d, &h, &m, &s);
            long long reg_sec = (long long)y * 365 * 86400 + (long long)mon * 30 * 86400 + (long long)d * 86400
                         + h * 3600 + m * 60 + s;
            if (reg_sec <= now_sec && now_sec - reg_sec <= 3600) {
                printf("||  %-6d | %-8d | %-6d | %-16s | %.1f ||\n",
                    reg->reg_id, reg->patient_id, reg->dept_id, reg->reg_time, reg->reg_fee);
                count++;
            }
        }
        reg = reg->next_doctor;
    }

    if (count == 0) {
        printf("||              暂无有效待接诊患者！                      ||\n");
        printf("==============================================================\n");
        system("pause");
        return;
    }
    printf("==============================================================\n");

    printf("请输入要接诊的挂号ID：");
    treat_id = putin_int_retry();

    // 查找选中挂号
    reg = self->reg_list;
    while (reg) {
        if (reg->reg_id == treat_id) {
            int y, mon, d, h, m, s;
            sscanf(reg->reg_time, "%d-%d-%d_%d:%d:%d", &y, &mon, &d, &h, &m, &s);
            long long reg_sec = (long long)y * 365 * 86400 + (long long)mon * 30 * 86400 + (long long)d * 86400
                         + h * 3600 + m * 60 + s;
            if (!(reg_sec <= now_sec && now_sec - reg_sec <= 3600)) {
                printf("|| 该挂号不在有效时间范围内（前1小时内）！||\n");
                system("pause");
                return;
            }
            if (reg->status != 1 && reg->status != 2) {
                printf("|| 该挂号已完成或不可接诊！||\n");
                system("pause");
                return;
            }

            // ===================== 按 reg_id 查询检查单 =====================
            int has_undone_exam = 0;
            int has_any_exam = 0;
            Consultation *exist_consult = NULL;

            c = sys->consult_head;
            while (c) {
                if (c->reg_id == reg->reg_id) {
                    exist_consult = c;
                    break;
                }
                c = c->next_global;
            }

            has_any_exam = 0;
            has_undone_exam = 0;
            e = sys->exam_head;
            while (e) {
                if (e->reg_id == reg->reg_id) {
                    has_any_exam = 1;
                    if (e->status == 0) {
                        has_undone_exam = 1;
                        break;
                    }
                }
                e = e->next_global;
            }

            if (has_any_exam == 0) {
                exist_consult = NULL;
                has_undone_exam = 0;
            }

            // ===================== 菜单 =====================
            printf("=====================================================\n");
            printf("||                 患者接诊                        ||\n");
            printf("||=================================================||\n");

            if (has_any_exam == 0) {
                printf("||              1. 无需检查 → 直接诊断             ||\n");
            } else {
                printf("||              1. （已开检查，不可直接诊断）      ||\n");
            }
            printf("||              2. 开具检查单（可多次开）          ||\n");
            if (has_any_exam == 1 && has_undone_exam == 0) {
                printf("||              3. 全部检查完成 → 填写诊断结果     ||\n");
            }
            printf(" 请选择：");
            choice = putin_int_retry();

            // ===================== 3. 补充诊断 =====================
            if (choice == 3) {
                if (has_any_exam == 0 || has_undone_exam == 1 || !exist_consult) {
                    printf("|| 无法填写诊断！||\n");
                    system("pause");
                    return;
                }

                char symptom[200], diagnosis[200], advice[200];
                while (1) {
                    printf(" 请输入症状描述（不能为空）：");
                    fgets(symptom, 200, stdin);
                    symptom[strcspn(symptom, "\n")] = 0;
                    if (strlen(symptom) == 0) {
                        printf("症状描述不能为空！请重新输入\n");
                        continue;
                    }

                    printf(" 请输入诊断结果（不能为空）：");
                    fgets(diagnosis, 200, stdin);
                    diagnosis[strcspn(diagnosis, "\n")] = 0;
                    if (strlen(diagnosis) == 0) {
                        printf("诊断结果不能为空！请重新输入\n");
                        continue;
                    }

                    printf(" 请输入医嘱（不能为空）：");
                    fgets(advice, 200, stdin);
                    advice[strcspn(advice, "\n")] = 0;
                    if (strlen(advice) == 0) {
                        printf("医嘱不能为空！请重新输入\n");
                        continue;
                    }
                    break;
                }

                strcpy(exist_consult->symptom, symptom);
                strcpy(exist_consult->diagnosis, diagnosis);
                strcpy(exist_consult->advice, advice);

                exist_consult->status = 1;
                reg->status = 0;

                saveConsultation(sys->consult_head);
                saveRegistration(sys->reg_head);
                saveExamination(sys->exam_head);

                printf("|| 诊断完成，挂号已结束！||\n");
                system("pause");
                return;
            }

            // ===================== 1. 直接诊断 =====================
            if (choice == 1) {
                if (has_any_exam != 0) {
                    printf("|| 已开检查，不可直接诊断！||\n");
                    system("pause");
                    return;
                }

                // 问诊ID = 文件最大ID + 1（和你数据对齐）
                int max_cid = 0;
                Consultation *tc = sys->consult_head;
                while (tc) {
                    if (tc->consult_id > max_cid) max_cid = tc->consult_id;
                    tc = tc->next_global;
                }

                new_con = (Consultation*)malloc(sizeof(Consultation));
                memset(new_con, 0, sizeof(Consultation));
                new_con->consult_id = max_cid + 1;
                new_con->reg_id = reg->reg_id;
                new_con->patient_id = reg->patient_id;
                new_con->doctor_id = self->id;
                strcpy(new_con->doctor_name, self->name);
                new_con->dept_id = reg->dept_id;

                // 时间格式严格匹配：2026-04-01 09:00:00
                char consult_time_str[30];
                sprintf(consult_time_str, "%04d-%02d-%02d %02d:%02d:%02d",
                    now.year, now.month, now.day, now.hour, now.min, now.sec);
                strcpy(new_con->consult_time, consult_time_str);

                // 【加入非空校验 + 输错可返回重输】
                char symptom[200], diagnosis[200], advice[200];
                while (1) {
                    printf(" 请输入症状描述（不能为空）：");
                    fgets(symptom, 200, stdin);
                    symptom[strcspn(symptom, "\n")] = 0;
                    if (strlen(symptom) == 0) {
                        printf("症状描述不能为空！请重新输入\n");
                        continue;
                    }

                    printf(" 请输入诊断结果（不能为空）：");
                    fgets(diagnosis, 200, stdin);
                    diagnosis[strcspn(diagnosis, "\n")] = 0;
                    if (strlen(diagnosis) == 0) {
                        printf("诊断结果不能为空！请重新输入\n");
                        continue;
                    }

                    printf(" 请输入医嘱（不能为空）：");
                    fgets(advice, 200, stdin);
                    advice[strcspn(advice, "\n")] = 0;
                    if (strlen(advice) == 0) {
                        printf("医嘱不能为空！请重新输入\n");
                        continue;
                    }
                    break;
                }

                strcpy(new_con->symptom, symptom);
                strcpy(new_con->diagnosis, diagnosis);
                strcpy(new_con->advice, advice);

                new_con->need_check = 0;
                strcpy(new_con->check_item, "无");
                strcpy(new_con->check_result, "无");
                new_con->status = 1;

                reg->status = 0;

                if (!sys->consult_head) sys->consult_head = new_con;
                else {
                    Consultation *t = sys->consult_head;
                    while (t->next_global) t = t->next_global;
                    t->next_global = new_con;
                }

                bindConsultation(sys);
                saveConsultation(sys->consult_head);
                saveRegistration(sys->reg_head);
                saveExamination(sys->exam_head);

                printf("|| 直接诊断完成！||\n");
                system("pause");
                return;
            }

            // ===================== 2. 开检查 =====================
            if (choice == 2) {
                Consultation *target_consult = NULL;
                c = sys->consult_head;
                while (c) {
                    if (c->reg_id == reg->reg_id) {
                        target_consult = c;
                        break;
                    }
                    c = c->next_global;
                }

                // 新建问诊（ID对齐文件 + 字段100%完整，绝不漏存）
                if (!target_consult) {
                    int max_cid = 0;
                    Consultation *tc = sys->consult_head;
                    while (tc) {
                        if (tc->consult_id > max_cid) max_cid = tc->consult_id;
                        tc = tc->next_global;
                    }

                    target_consult = (Consultation*)malloc(sizeof(Consultation));
                    memset(target_consult, 0, sizeof(Consultation));
                    target_consult->consult_id = max_cid + 1;
                    target_consult->reg_id = reg->reg_id;
                    target_consult->patient_id = reg->patient_id;
                    target_consult->doctor_id = self->id;
                    strcpy(target_consult->doctor_name, self->name);
                    target_consult->dept_id = reg->dept_id;

                    char consult_time_str[30];
                    sprintf(consult_time_str, "%04d-%02d-%02d %02d:%02d:%02d",
                        now.year, now.month, now.day, now.hour, now.min, now.sec);
                    strcpy(target_consult->consult_time, consult_time_str);

                    // ====================== 核心修复：所有字段强制写满 ======================
                    strcpy(target_consult->symptom, "待补充");
                    strcpy(target_consult->diagnosis, "待补充");
                    strcpy(target_consult->advice, "待补充");
                    target_consult->need_check = 1;
                    strcpy(target_consult->check_item, "待开单");   // 绝对不空
                    strcpy(target_consult->check_result, "待检查"); // 绝对不空
                    target_consult->status = 2;

                    if (!sys->consult_head) sys->consult_head = target_consult;
                    else {
                        Consultation *t = sys->consult_head;
                        while (t->next_global) t = t->next_global;
                        t->next_global = target_consult;
                    }
                    bindConsultation(sys);
                    saveConsultation(sys->consult_head);
                    saveRegistration(sys->reg_head);
                }

                // 选择检查项目
                printf("||==================================================||\n");
                printf("||                   检查项目                       ||\n");
                ck = sys->check_item_head;
                while (ck) {
                    printf("||  ID:%-3d  %-10s  %-4.0f元                      ||\n", ck->check_id, ck->name, ck->fee);
                    ck = ck->next;
                }
                printf("||==================================================||\n");
                printf(" 选择检查ID：");
                select_id = putin_int_retry();

                sel = sys->check_item_head;
                while (sel && sel->check_id != select_id) sel = sel->next;
                if (!sel) {
                    printf("|| 无效ID！||\n");
                    system("pause");
                    return;
                }

                // 把检查项目名称同步写入问诊，保证文件字段完整
                strcpy(target_consult->check_item, sel->name);

                // 检查ID = 文件最大ID + 1（对齐你的数据）
                int max_eid = 0;
                Examination *te = sys->exam_head;
                while (te) {
                    if (te->exam_id > max_eid) max_eid = te->exam_id;
                    te = te->next_global;
                }

                new_exam = (Examination*)malloc(sizeof(Examination));
                memset(new_exam, 0, sizeof(Examination));
                new_exam->exam_id = max_eid + 1;
                new_exam->consult_id = target_consult->consult_id;
                new_exam->reg_id = reg->reg_id;
                new_exam->patient_id = reg->patient_id;
                new_exam->doctor_id = self->id;
                new_exam->staff_id = 0;
                strcpy(new_exam->exam_type, sel->name);
                new_exam->exam_fee = sel->fee;
                new_exam->status = 0;

                // 创造时间严格匹配：2026-04-01_09:00:00
                char create_time_str[30];
                sprintf(create_time_str, "%04d-%02d-%02d_%02d:%02d:%02d",
                    now.year, now.month, now.day, now.hour, now.min, now.sec);
                strcpy(new_exam->create_time, create_time_str);
                strcpy(new_exam->exam_time, "待检查");
                strcpy(new_exam->exam_result, "未出结果");

                new_exam->next_global = NULL;
                new_exam->next_patient = NULL;
                new_exam->next_doctor = NULL;
                new_exam->next_staff = NULL;

                if (!sys->exam_head) sys->exam_head = new_exam;
                else {
                    Examination *tail = sys->exam_head;
                    while (tail->next_global) tail = tail->next_global;
                    tail->next_global = new_exam;
                }

                reg->status = 2;
                target_consult->status = 2;
                target_consult->need_check = 1;

                bindExamination(sys);
                saveConsultation(sys->consult_head);
                saveRegistration(sys->reg_head);
                saveExamination(sys->exam_head);

                printf("|| 已成功开具检查：%-10s ||\n", sel->name);
                system("pause");
                return;
            }

            // 无效选择 → 返回，不退出
            printf("|| 无效选择！||\n");
            system("pause");
            return;
        }
        reg = reg->next_doctor;
    }

    printf("|| 未找到该挂号！||\n");
    printf("=====================================================\n");
    system("pause");
}


// 【终极修复版】日期转星期几（1=周一，2=周二，3=周三…7=周日）
int getRealWeekday(int year, int month, int day)
{
    if (month < 3) {
        month += 12;
        year--;
    }
    // 蔡勒公式，返回 0=周六，1=周日，2=周一，3=周二，4=周三，5=周四，6=周五
    int h = (day + 13 * (month + 1) / 5 + year + year / 4 - year / 100 + year / 400) % 7;
    // 转成 1=周一，2=周二，3=周三，4=周四，5=周五，6=周六，7=周日
    int map[] = {6, 7, 1, 2, 3, 4, 5};
    return map[h];
}

// 【终极修复版】医生登录（自动读取今天星期几，和你work_time格式100%匹配）
Doctor* doctorLogin(AppSystem *sys)
{
    Doctor* doc_head = sys->doc_head;
    Leave* leave_head = sys->leave_head;
    DateTime now = sys->current_time;

    if (!doc_head) {
        system("cls");
        printf("=====================================================\n");
        printf("||                  系统提示                       ||\n");
        printf("=====================================================\n");
        printf("||              暂无医生数据，无法登录             ||\n");
        printf("=====================================================\n");
        system("pause");
        return NULL;
    }

    system("cls");
    printf("=====================================================\n");
    printf("||                  医生登录                       ||\n");
    printf("=====================================================\n");

    char input_acc[30] = {0};
    char input_pwd[30] = {0};

    printf("  账号：");
    scanf("%29s", input_acc);
    printf("  密码：");
    scanf("%29s", input_pwd);

    printf("=====================================================\n");

    if (strlen(input_acc) == 0 || strlen(input_pwd) == 0) {
        system("cls");
        printf("=====================================================\n");
        printf("||                  登录失败                       ||\n");
        printf("=====================================================\n");
        printf("||            账号或密码错误，请重新输入！         ||\n");
        printf("=====================================================\n");
        system("pause");
        return NULL;
    }

    Doctor *p = doc_head;
    while (p != NULL) {
        if (strcmp(p->account, input_acc) == 0 && strcmp(p->password, input_pwd) == 0)
        {
            // 1. 判断是否请假
            int is_on_leave = 0;
            Leave *l = leave_head;
            while (l) {
                if (l->doctor_id == p->id) {
                    is_on_leave = 1;
                    break;
                }
                l = l->next;
            }

            // 2. 自动获取今天星期几（和你work_time格式完全匹配）
            char *week[] = {"周一", "周二", "周三", "周四", "周五", "周六", "周日"};
            int today = getRealWeekday(now.year, now.month, now.day);
            char today_str[2];
            sprintf(today_str, "%d", today);

            // 3. 判断今天是否出诊
            int can_work = strstr(p->work_time, today_str) != NULL;

            system("cls");
            printf("=====================================================\n");
            printf("||                  登录成功                       ||\n");
            printf("=====================================================\n");
            printf("||        欢迎您，%-8s 医生！                  ||\n", p->name);
            printf("||        出诊时间：%-18s             ||\n", p->work_time);

            if (is_on_leave) {
                printf("||        状态：【请假中】禁止使用所有功能         ||\n");
            } else if (!can_work) {
                printf("||        状态：【%s不出诊】无法接诊             ||\n", week[today-1]);
            } else {
                printf("||        状态：【正常出诊】可使用全部功能         ||\n");
            }

            printf("=====================================================\n");
            system("pause");
            return p;
        }
        p = p->next;
    }

    system("cls");
    printf("=====================================================\n");
    printf("||                  登录失败                       ||\n");
    printf("=====================================================\n");
    printf("||            账号或密码错误，请重新输入！         ||\n");
    printf("=====================================================\n");
    system("pause");
    return NULL;
}
// 医生功能菜单（严格按要求：请假全锁 | 未值班仅查看 | 正常全开）
void doctorMenu(Doctor* self, AppSystem *sys) {
    if (!self) return;
    int choice;

    // ===================== 状态判断 =====================
    // 1. 是否请假
    int is_on_leave = 0;
    Leave *l = sys->leave_head;
    while (l) {
        if (l->doctor_id == self->id) {
            is_on_leave = 1;
            break;
        }
        l = l->next;
    }

    // 2. 自动获取今天星期几（真实系统时间）
    DateTime now = sys->current_time;
    int today = getRealWeekday(now.year, now.month, now.day);
    char today_str[2];
    sprintf(today_str, "%d", today);
    int can_work = strstr(self->work_time, today_str) != NULL;
    // ====================================================

    while (1) {
        system("cls");
        printf("====================================================\n");
        printf("||                医生工作界面                    ||\n");
        printf("||================================================||\n");
        printf("||  姓名：%-16s                        ||\n", self->name);

        if (is_on_leave)
            printf("||  状态：【请假中——全部业务禁用】                ||\n");
        else if (!can_work)
            printf("||  状态：【今日未值班——仅可查看】                ||\n");
        else
            printf("||  状态：【正常出诊——全部功能开放】              ||\n");

        printf("||================================================||\n");
        printf("||  1.查看个人信息    2.查看请假记录              ||\n");
        printf("||  3.修改账号密码                                ||\n");  // <-- 这里加了
        printf("||------------------------------------------------||\n");
        printf("||  4.叫号/看诊/检查  5.住院       6.处方/发药    ||\n");
        printf("||================================================||\n");
        printf("||  0.退出登录                                    ||\n");
        printf("====================================================\n");
        printf(" 请输入操作：");
        choice = putin_int_retry();

        // ===================== 权限拦截 =====================
        switch (choice) {
            case 1:
                showDoctorInfo(self);
                break;

            case 2:
                doctorShowMyLeave(self);
                break;

            case 3:  // <-- 这里加了修改密码
                doctorChangeSelfAccountPwd(sys, self);
                break;

            case 4:
                if (is_on_leave) {
                    printf("|| 请假中，无法使用！||\n");
                    system("pause");
                } else if (!can_work) {
                    // 未值班 → 只查看挂号记录
                    doctorShowMyReg(self);
                } else {
                    // 正常出诊 → 完整菜单
                    doctorMenu_RegAndTreat(self, sys);
                }
                break;

            case 5:
                if (is_on_leave) {
                    printf("|| 请假中，无法使用！||\n");
                    system("pause");
                } else if (!can_work) {
                    // 未值班 → 只查看住院记录
                    doctorShowMyHospital(self);
                } else {
                    // 正常出诊 → 可开住院
                    doctorMenu_Hospital(self, sys);
                }
                break;

            case 6:
                if (is_on_leave) {
                    printf("|| 请假中，无法使用！||\n");
                    system("pause");
                } else if (!can_work) {
                    // 未值班 → 只查看处方记录
                    doctorShowMyDrugOrders(self, sys);
                } else {
                    // 正常出诊 → 可开处方
                    doctorMenu_MedAndExam(self, sys);
                }
                break;

            case 0:
                system("cls");
                printf("=====================================================\n");
                printf("||               已退出登录！                     ||\n");
                printf("=====================================================\n");
                system("pause");
                return;

            default:
                printf("|| 输入错误！||\n");
                system("pause");
                break;
        }
    }
}

// ===================== 医生自己修改 账户 + 密码 =====================
void doctorChangeSelfAccountPwd(AppSystem *sys, Doctor *self)
{
    system("cls");
    printf("=====================================================\n");
    printf("||               修改账户密码                     ||\n");
    printf("=====================================================\n");

    char old_pwd[30];
    char new_account[30];
    char new_pwd[30];

    // 1. 验证当前密码
    printf(" 输入当前密码：");
    scanf("%29s", old_pwd);
    if (strcmp(old_pwd, self->password) != 0) {
        printf("|| 原密码错误！||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // 2. 输入新账户
    printf(" 当前账户：%s\n", self->account);
    printf(" 输入新账户：");
    scanf("%29s", new_account);

    // 检查账户是否重复（不能跟别人一样）
    Doctor *check = sys->doc_head;
    while (check) {
        if (check->id != self->id && strcmp(check->account, new_account) == 0) {
            printf("|| 该账户已被使用！||\n");
            printf("=====================================================\n");
            system("pause");
            return;
        }
        check = check->next;
    }

    // 3. 输入新密码
    printf(" 输入新密码：");
    scanf("%29s", new_pwd);

    // 新密码不能和原来一样
    if (strcmp(new_pwd, old_pwd) == 0) {
        printf("|| 新密码不能与原密码相同！||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // 4. 保存
    strcpy(self->account, new_account);
    strcpy(self->password, new_pwd);
    saveDoctor(sys->doc_head);

    printf("|| 账户密码修改成功！||\n");
    printf("=====================================================\n");
    system("pause");
}
void showDoctorInfo(Doctor *self) {
    system("cls");
    printf("=====================================================\n");
    printf("||                  医生个人信息                   ||\n");
    printf("=====================================================\n");
    printf("||  工号: %-10d                               ||\n", self->id);
    printf("||  姓名: %-10s                               ||\n", self->name);
    printf("||  性别: %-10s                               ||\n", self->gender);
    printf("||  职称: %-10d                               ||\n", self->title);
    printf("||  科室: %-10d                               ||\n", self->dept_id);
    printf("||  专长: %-10s                               ||\n", self->major);
    printf("||  出诊时间: %-16s                     ||\n", self->work_time);
    printf("||  挂号费: %-10d                             ||\n", self->fee);
    printf("||  日上限: %-10d                             ||\n", self->max_accept);
    printf("||  状态: %-10d                               ||\n", self->state);
    printf("=====================================================\n");
    system("pause");
}
void doctorMenu_RegAndTreat_OnlyView(Doctor* self, AppSystem *sys) {
    int choice;
    while (1) {
        system("cls");
        printf("====================================================\n");
        printf("||           叫号/看诊/检查（仅查看）            ||\n");
        printf("||================================================||\n");
        printf("|| 1. 查看我的挂号    2. 【接诊已禁用】           ||\n");
        printf("|| 3. 查看看诊记录    4. 查看检查结果             ||\n");
        printf("||================================================||\n");
        printf("|| 0. 返回                                         ||\n");
        printf("====================================================\n");
        printf("请选择：");
        choice = putin_int_retry();

        switch (choice) {
            case 1: doctorShowMyReg(self); break;
            case 2: printf("今日不出诊，无法接诊！\n"); system("pause"); break;
            case 3: doctorShowMyConsult(self); break;
            case 4: doctorShowMyExamination(self); break;
            case 0: return;
            default: printf("输入错误！\n"); system("pause"); break;
        }
    }
}
// 子菜单：挂号/看诊/检查 整合版
void doctorMenu_RegAndTreat(Doctor* self, AppSystem *sys) {
    int choice;

    // ? 进入菜单前，先自动检查并更新挂号过期状态
    autoMarkExpiredReg(sys);

    while (1) {
        system("cls");
        printf("====================================================\n");
        printf("||              叫号/看诊/检查                    ||\n");
        printf("||================================================||\n");
        printf("||              1. 查看我的挂号                   ||\n");
        printf("||              2. 开展看诊/开检查                ||\n");
        printf("||              3. 查看我的看诊记录               ||\n");
        printf("||              4. 查看我开的检查结果             ||\n");
        printf("||================================================||\n");
        printf("||              0. 返回上一级                     ||\n");
        printf("====================================================\n");
        printf("|| 请输入操作：");
        choice = putin_int_retry();
        printf("||\n");

        switch (choice) {
            case 1:
                doctorShowMyReg(self);
                break;
            case 2:
                doctorTreatPatient(sys, self);
                break;
            case 3:
                doctorShowMyConsult(self);
                break;
            case 4:
                doctorShowMyExamination(self);
                break;
            case 0:
                return;
            default:
                printf("|| 输入错误！                                     ||\n");
                printf("=====================================================\n");
                system("pause");
                break;
        }
    }
}

// 子菜单：住院相关
void doctorMenu_Hospital(Doctor* self, AppSystem *sys) {
    int choice;
    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||              住院相关                           ||\n");
        printf("||=================================================||\n");
        printf("||              1. 开具住院                        ||\n");
        printf("||              2. 查看我开具的住院记录            ||\n");
        printf("||=================================================||\n");
        printf("||              0. 返回上一级                      ||\n");
        printf("=====================================================\n");
        printf("|| 请输入操作：");
        choice = putin_int_retry();
        printf("||\n");

        switch (choice) {
            case 1:
                doctorAddHospital(self, sys);
                break;
            case 2:
                doctorShowMyHospital(self);
                break;
            case 0:
                return;
            default:
                printf("|| 输入错误！                                     ||\n");
                printf("=====================================================\n");
                system("pause");
                break;
        }
    }
}

// 子菜单：处方/发药相关（检查已移走）
void doctorMenu_MedAndExam(Doctor* self, AppSystem *sys) {
    int choice;
    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||                 处方/发药管理                   ||\n");
        printf("||=================================================||\n");
        printf("||              1. 开具处方单（药单）              ||\n");
        printf("||              2. 查看我的发药记录                ||\n");
        printf("||=================================================||\n");
        printf("||              0. 返回上一级                      ||\n");
        printf("=====================================================\n");
        printf("|| 请输入操作：");
        choice = putin_int_retry();
        printf("||\n");

        switch (choice) {
            case 1:
                doctorCreateDrugOrder(self, sys);
                break;
            case 2:
                doctorShowMyDrugOrders(self,sys);
                break;
            case 0:
                return;
            default:
                printf("|| 输入错误！                                     ||\n");
                printf("=====================================================\n");
                system("pause");
                break;
        }
    }
}

// 医生查看自己的挂号：全部 / 已就诊 / 当天未就诊 / 日期区间查询（带0返回）
void doctorShowMyReg(Doctor *self) {
    if (!self) return;

    int choice;
    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||      医生 %-6s (工号:%d) 的挂号管理          ||\n", self->name, self->id);
        printf("=====================================================\n");
        printf("||  1 查看全部挂号                                 ||\n");
        printf("||  2 只看【已就诊】                               ||\n");
        printf("||  3 只看【当天未就诊（有效）】                   ||\n");
        printf("||  4 按【日期区间】查询挂号                       ||\n");
        printf("||  0 返回上一级                                   ||\n");
        printf("=====================================================\n");
        printf("请选择：");
        choice = putin_int_retry();

        if (choice == 0) return;

        system("cls");
        printf("=====================================================\n");
        printf("||      医生 %-6s (工号:%d) 的挂号记录          ||\n", self->name, self->id);
        printf("=======================================================================\n");
        printf("||  挂号ID | 患者编号 | 科室ID | 挂号时间            | 费用 | 状态   ||\n");
        printf("||-------------------------------------------------------------------||\n");

        Registration *reg = self->reg_list;
        int count = 0;
        DateTime now;
        getCurrentTime(&now);
        char today[20];
        sprintf(today, "%04d-%02d-%02d", now.year, now.month, now.day);

        char startDate[20] = {0}, endDate[20] = {0};
        int backToMenu = 0; // 标记：是否要返回上一级

        if (choice == 4) {
            int y1, m1, d1, y2, m2, d2;

            // ========== 开始日期输入（支持0返回） ==========
            while (1) {
                printf("请输入开始日期（格式 YYYY-MM-DD，输0返回）：");
                scanf("%s", startDate);

                // ? 输 0 直接返回
                if (strcmp(startDate, "0") == 0) {
                    backToMenu = 1;
                    break;
                }

                // 格式校验
                if (sscanf(startDate, "%d-%d-%d", &y1, &m1, &d1) != 3) {
                    printf("→ 格式错误！请按 YYYY-MM-DD 输入！\n");
                    continue;
                }
                // 月份范围
                if (m1 < 1 || m1 > 12) {
                    printf("→ 月份必须在 1-12 之间！\n");
                    continue;
                }
                // 日期合理性
                int maxDay = 31;
                if (m1 == 4 || m1 == 6 || m1 == 9 || m1 == 11) maxDay = 30;
                else if (m1 == 2) maxDay = 28;
                if (d1 < 1 || d1 > maxDay) {
                    printf("→ 日期超出当月范围！\n");
                    continue;
                }
                break;
            }
            if (backToMenu) goto SHOW_END; // 直接跳去结束

            // ========== 结束日期输入（支持0返回） ==========
            while (1) {
                printf("请输入结束日期（格式 YYYY-MM-DD，输0返回）：");
                scanf("%s", endDate);

                // ? 输 0 直接返回
                if (strcmp(endDate, "0") == 0) {
                    backToMenu = 1;
                    break;
                }

                if (sscanf(endDate, "%d-%d-%d", &y2, &m2, &d2) != 3) {
                    printf("→ 格式错误！请按 YYYY-MM-DD 输入！\n");
                    continue;
                }
                if (m2 < 1 || m2 > 12) {
                    printf("→ 月份必须在 1-12 之间！\n");
                    continue;
                }
                int maxDay = 31;
                if (m2 == 4 || m2 == 6 || m2 == 9 || m2 == 11) maxDay = 30;
                else if (m2 == 2) maxDay = 28;
                if (d2 < 1 || d2 > maxDay) {
                    printf("→ 日期超出当月范围！\n");
                    continue;
                }
                // 必须 开始 <= 结束
                if (strcmp(startDate, endDate) > 0) {
                    printf("→ 结束日期不能早于开始日期！\n");
                    continue;
                }
                break;
            }
            if (backToMenu) goto SHOW_END;
        }

        // ==================== 正常显示数据 ====================
        while (reg) {
            int show = 0;
            if (choice == 1) show = 1;
            else if (choice == 2 && reg->status == 0) show = 1;
            else if (choice == 3 && reg->status == 1 && strstr(reg->reg_time, today)) show = 1;
            else if (choice == 4) {
                char regDate[11];
                strncpy(regDate, reg->reg_time, 10);
                regDate[10] = 0;
                if (strcmp(regDate, startDate) >= 0 && strcmp(regDate, endDate) <= 0) {
                    show = 1;
                }
            }

            if (show) {
                count++;
                const char *status;
                if (reg->status == 0) status = "已就诊";
                else if (reg->status == 1) status = "有效";
                else status = "已过期";

                printf("||  %-6d | %-8d | %-6d | %-18s | %-4.1f | %-6s ||\n",
                    reg->reg_id, reg->patient_id, reg->dept_id,
                    reg->reg_time, reg->reg_fee, status);
            }
            reg = reg->next_doctor;
        }

        if (count == 0)
            printf("||                      无匹配记录                                   ||\n");

        // 结束标签（输0时直接跳到这里）
        SHOW_END:
        printf("=======================================================================\n");
        system("pause");
    }
}
// 医生查看自己开具的住院记录
void doctorShowMyHospital(Doctor *self) {
    system("cls");
    if (self->hosp_list == NULL) {
        printf("=====================================================\n");
        printf("||              暂无住院记录                       ||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    printf("=====================================================\n");
    printf("||            我开具的住院记录                     ||\n");
    printf("=====================================================\n");
    
    Hospitalization *h = self->hosp_list;
    while (h != NULL) {
        printf("|| 住院编号：%-8d                              ||\n", h->hosp_id);
        printf("|| 患者编号：%-8d                              ||\n", h->patient_id);
        printf("|| 科室编号：%-8d                              ||\n", h->dept_id);
        printf("|| 入院时间：%-16s                      ||\n", h->in_time);
        printf("|| 出院时间：%-16s                      ||\n", h->out_time);
        printf("|| 病房号：%-10s                              ||\n", h->room_no);
        printf("|| 床位号：%-10s                              ||\n", h->bed_no);
        printf("|| 住院费用：%8.1f 元                           ||\n", h->hosp_fee);
        
        char status[20];
        if (h->status == 1) strcpy(status, "待办理");
        else if (h->status == 2) strcpy(status, "住院中");
        else strcpy(status, "已出院");
        printf("|| 当前状态：%-10s                            ||\n", status);
        
        printf("||-------------------------------------------------||\n");
        h = h->next_doctor;
    }
    printf("=====================================================\n");
    system("pause");
}
// 医生开具住院
void doctorAddHospital(Doctor *self, AppSystem *sys) {
    system("cls");
    printf("=====================================================\n");
    printf("||           医生 - 开具住院申请                   ||\n");
    printf("=====================================================\n");

    int pid;
    printf("请输入患者ID：");
    pid = putin_int_retry();

    Patients *pat = sys->pat_head;
    while (pat && pat->id != pid) pat = pat->next;
    if (!pat) {
        printf("||  患者不存在！                                   ||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // ===================== 新增逻辑 =====================
    // 医生开住院 → 自动把该患者的有效挂号标为 “已住院/已完成”
    Registration *reg = sys->reg_head;
    while (reg != NULL) {
        // 找到该患者、当前科室、未就诊/有效挂号
        if (reg->patient_id == pid && reg->dept_id == self->dept_id && reg->status == 1) {
            reg->status = 2;  // 1=待就诊  2=已就诊/已住院
            break;
        }
        reg = reg->next_patient;
    }
    // ====================================================

    // 创建住院记录
    Hospitalization *h = (Hospitalization*)malloc(sizeof(Hospitalization));
    h->hosp_id = rand() % 9000 + 1001;
    h->patient_id = pid;
    h->doctor_id = self->id;
    h->staff_id = 0;
    h->dept_id = self->dept_id;
    h->status = 1;  // 1=待办理住院
    strcpy(h->in_time, "");
    strcpy(h->out_time, "");
    strcpy(h->room_no, "");
    strcpy(h->bed_no, "");
    h->hosp_fee = 0;

    // 三条链表挂载（全局、患者、医生）
    h->next_global = sys->hosp_head;
    sys->hosp_head = h;
    h->next_patient = pat->hosp_list;
    pat->hosp_list = h;
    h->next_doctor = self->hosp_list;
    self->hosp_list = h;
    h->next_staff = NULL;

    printf("||  住院已开具！                                   ||\n");
    printf("||  住院ID：%-4d                                   ||\n", h->hosp_id);
    printf("||  患者：%-6s                                   ||\n", pat->name);
    printf("||  状态：待办理                                   ||\n");
    printf("=====================================================\n");
    system("pause");
}

// 医生查看自己的就诊记录（纯C，最新时间在前 + 完美对齐 + 状态优化）
void doctorShowMyConsult(Doctor *self) {
    Consultation *arr[500];
    Consultation *p;
    int total = 0;
    int i, j;
    char status_str[20];

    system("cls");
    printf("====================================================================================================================\n");
    printf("||                                            医生 %-6s 的就诊记录                                              ||\n", self->name);
    printf("====================================================================================================================\n");
    printf("|| 就诊ID | 挂号ID | 患者ID | 就诊时间           | 症状           | 诊断           | 医嘱           | 状态        ||\n");
    printf("||----------------------------------------------------------------------------------------------------------------||\n");

    // 1. 读取到数组
    p = self->consult_list;
    while (p != NULL && total < 500) {
        arr[total++] = p;
        p = p->next_doctor;
    }

    // 2. 冒泡排序（最新时间在前）
    for (i = 0; i < total - 1; i++) {
        for (j = 0; j < total - i - 1; j++) {
            if (strcmp(arr[j]->consult_time, arr[j+1]->consult_time) < 0) {
                Consultation *temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }

    // 3. 输出（严格对齐，不溢出）
    for (i = 0; i < total; i++) {
        Consultation *c = arr[i];
        if (c->status == 1)
            strcpy(status_str, "已完成");
        else if (c->status == 2)
            strcpy(status_str, "待检查");
        else
            strcpy(status_str, "已过期");

        printf("|| %-6d | %-6d | %-6d | %-18s| %-14.14s | %-14.14s | %-14.14s | %-8s    ||\n",
            c->consult_id, c->reg_id, c->patient_id, c->consult_time,
            c->symptom, c->diagnosis, c->advice, status_str);
    }

    if (total == 0) {
        printf("||                                      暂无就诊记录！                                                 ||\n");
    } else {
        printf("||----------------------------------------------------------------------------------------------------------------||\n");
        printf("||                                          共 %-3d 条就诊记录                                                     ||\n", total);
    }
    printf("====================================================================================================================\n");
    system("pause");
}

// 医生查看检查记录（格式不变 + 最新的在最上边）
void doctorShowMyExamination(Doctor *self) {
    // 纯C 所有变量提前定义
    Examination *arr[500];
    Examination *e;
    int total = 0;
    int i, j;
    char status_str[20];

    system("cls");
    printf("=========================================================================================================\n");
    printf("||                                        医生 %-6s 的检查记录                                       ||\n", self->name);
    printf("=========================================================================================================\n");
    printf("|| 检查ID   就诊ID   患者ID   检查类型       检查时间            检查结果           费用      状态     ||\n");
    printf("||-----------------------------------------------------------------------------------------------------||\n");

    // 1. 把检查记录读进数组
    e = self->exam_list;
    while (e != NULL && total < 500) {
        arr[total++] = e;
        e = e->next_doctor;
    }

    // 2. 排序：最新时间在前（不改动原链表）
    for (i = 0; i < total - 1; i++) {
        for (j = 0; j < total - i - 1; j++) {
            if (strcmp(arr[j]->exam_time, arr[j+1]->exam_time) < 0) {
                Examination *temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }

    // 3. 原样输出（格式完全不变）
    for (i = 0; i < total; i++) {
        e = arr[i];
        if (e->status == 0)
            strcpy(status_str, "待检查");
        else if (e->status == 1)
            strcpy(status_str, "已完成");
        else
            strcpy(status_str, "已取消");

        printf("|| %-8d %-8d %-8d %-15s%-18s %-18s %-8.1f %-8s  ||\n",
            e->exam_id, e->consult_id, e->patient_id, e->exam_type,
            e->exam_time, e->exam_result, e->exam_fee, status_str);
    }

    if (total == 0) {
        printf("||                                              暂无检查记录！                                             ||\n");
    }
    printf("=========================================================================================================\n");
    system("pause");
}

// 医生查看自己的发药记录
void doctorShowMyDrugOrders(Doctor *self, AppSystem *sys) {
    system("cls");
    printf("\n===============================================================================\n");
    printf("|| %-73s ||\n", "                        医 生 处 方 记 录");
    printf("||===========================================================================||\n");

    DrugOrder *order = self->order_list;
    int count = 0;

    while (order != NULL) {
        count++;
        char status[20];
        if (order->status == 0) strcpy(status, "待发药");
        else if (order->status == 1) strcpy(status, "已发药");
        else strcpy(status, "已取消");

        // 药单头部信息 - 统一使用定宽占位符
        printf("||  药单ID：%-4d  患者ID：%-4d  时间：%-19s  状态：%-10s ||\n",
               order->do_id, order->patient_id, order->create_time, status);
        printf("||---------------------------------------------------------------------------||\n");

        // 表头：调整了宽度以适配中文字符在终端的显示效果
        printf("||  %-10s | %-20s | %-8s | %-10s | %-10s ||\n",
               "明细ID", "药品名称", "数量", "单价", "小计");
        printf("||-------------|----------------------|----------|------------|------------||\n");

        // 遍历该药单的药品明细
        DrugItem *item = order->item_list;
        float order_total = 0.0;
        while (item != NULL) {
            Medicine *med = sys->med_head;
            while (med && med->med_id != item->med_id) med = med->next;

            char *name = med ? med->common_name : "未知药品";
            float price = med ? med->sell_price : 0.0;
            float subtotal = price * item->quantity;
            order_total += subtotal;

            // 药品名称占位符调宽，防止中文溢出导致右边框错位
            printf("||  %-11d | %-20s | %-8d | %-10.2f | %-10.2f ||\n",
                   item->item_id, name, item->quantity, price, subtotal);

            item = item->next_order;
        }

        printf("||---------------------------------------------------------------------------||\n");
        printf("||                                                   合计总额: %-11.2f ||\n", order_total);
        printf("||===========================================================================||\n");
        
        order = order->next_doctor;
    }

    if (count == 0) {
        printf("|| %-73s ||\n", "                         暂无处方记录！");
    }

    printf("===============================================================================\n");
    system("pause");
}

// 医生开具处方单（支持添加药品明细，item_id全局自增）
void doctorCreateDrugOrder(Doctor *self, AppSystem *sys) {
    system("cls");
    printf("=====================================================\n");
    printf("||%-49s||\n", "                    医生开具处方");
    printf("=====================================================\n");

    int patient_id;
    printf("||  请输入患者ID：");
    patient_id = putin_int_retry();
    printf("\n");

    Patients *pat = sys->pat_head;
    while (pat && pat->id != patient_id) pat = pat->next;
    if (!pat) {
        printf("||%-49s||\n", "  未找到该患者！");
        printf("=====================================================\n");
        system("pause");
        return;
    }
    
    Registration *valid_reg = pat->reg_list;
    int found_reg = 0;
    while (valid_reg) {
        // 校验：必须是本医生的挂号，且状态为活跃（假设1为已挂号待诊，具体看你status定义）
        if (valid_reg->doctor_id == self->id && valid_reg->status == 1) {
            found_reg = 1;
            break;
        }
        valid_reg = valid_reg->next_patient;
    }

    if (!found_reg) {
        printf("||%-49s||\n", "  错误：该患者当前没有您的有效挂号单！");
        printf("||%-49s||\n", "  请告知患者先前往挂号窗口挂号。");
        printf("=====================================================\n");
        system("pause");
        return;
    }
    
    // ========== 确认患者信息 ==========
	printf("\n=====================================================\n");
	printf("||%-49s||\n", "                  患者信息确认");
	printf("=====================================================\n");
	printf("||  患者ID：%-39d||\n", pat->id);
	printf("||  姓名：%-41s||\n", pat->name);
	printf("||  性别：%-41s||\n", pat->gender);
	printf("||  年龄：%-41d||\n", pat->age);
	printf("||  电话：%-41s||\n", pat->phone);
	printf("||  身份证：%-39s||\n", pat->idCard);
	printf("=====================================================\n");
	printf("||  确认开处方？(Y/N)：");

	char confirm[10];
	scanf("%9s", confirm);
	
	if (confirm[0] != 'Y' && confirm[0] != 'y'&&confirm[0] != 'N' && confirm[0] != 'n'){
		printf("||%-49s||\n", "  输入错误！");
		printf("=====================================================\n");
	    system("pause");
		return; 
	}

	if (confirm[0] != 'Y' && confirm[0] != 'y') {
	    printf("||%-49s||\n", "  已取消开处方");
    	printf("=====================================================\n");
	    system("pause");
    	return;
	}

    // 创建新药单
    int max_do_id = 0;
    DrugOrder *o = sys->order_head;
    while (o) {
        if (o->do_id > max_do_id) max_do_id = o->do_id;
        o = o->next_global;
    }
    int new_do_id = max_do_id + 1;

    DrugOrder *new_order = (DrugOrder *)malloc(sizeof(DrugOrder));
    memset(new_order, 0, sizeof(DrugOrder));

    new_order->do_id = new_do_id;
    new_order->reg_id = valid_reg->reg_id;
    new_order->patient_id = patient_id;
    new_order->doctor_id = self->id;
    new_order->staff_id = 0;
    new_order->status = 0;

    DateTime now;
    getCurrentTime(&now);
    sprintf(new_order->create_time, "%04d-%02d-%02d_%02d:%02d",
            now.year, now.month, now.day, now.hour, now.min);

    // 挂到全局链表
   // 将 new_order 设为最后一个节点
    new_order->next_global = NULL;

    if (sys->order_head == NULL) {
        // 如果链表为空，直接作为头节点
        sys->order_head = new_order;
    } else {
        // 如果链表不为空，寻找尾节点
        DrugOrder *temp = sys->order_head;
        while (temp->next_global != NULL) {
            temp = temp->next_global;
        }
        // 将新节点连接到尾部
        temp->next_global = new_order;
    }

    // ========== 输入药品明细 ==========
    printf("\n=====================================================\n");
    printf("||%-49s||\n", "              添加药品（输入0结束）");
    printf("=====================================================\n");

    float total_amount = 0.0;
    
    // ========== 输入药品明细前打印药品列表 ==========
    printf("\n======================== 可选药品价目表 ========================\n");
    printf("ID   名称             售价    | ID   名称             售价\n");
    printf("----------------------------------------------------------------\n");
    
    Medicine *p = sys->med_head;
    int count = 0;
    while (p) {
        // 打印一个药品（限制名称显示长度为15）
        printf("%-4d %-16.15s %-7.2f", p->med_id, p->common_name, p->sell_price);
        count++;
        
        if (count % 2 == 0) printf("\n"); // 每两个药品换一行
        else printf(" | "); // 中间分隔符
        
        p = p->next;
    }
    if (count % 2 != 0) printf("\n"); // 最后一行补换行
    printf("----------------------------------------------------------------\n");


    while (1) {
        printf("\n||  请输入药品编号（0结束）：");
        int med_id = putin_int_retry();
        if (med_id == 0) break;

        // 查找药品
        Medicine *med = sys->med_head;
        while (med && med->med_id != med_id) med = med->next;
        if (!med) {
            printf("||%-49s||\n", "  药品不存在！");
            continue;
        }

        printf("||  药品：%-20s  售价：%.2f\n", med->common_name, med->sell_price);
        printf("||  请输入数量：");
        int qty = putin_int_retry();
        if (qty <= 0) {
            printf("||%-49s||\n", "  数量必须大于0！");
            continue;
        }    
        if (qty > 50) {
            printf("||%-49s||\n", "  数量不能大于50！");
            continue;
        }    

        // 计算全局最大 item_id
        int max_item_id = 0;
        DrugItem *it = sys->item_head;
        while (it) {
            if (it->item_id > max_item_id) max_item_id = it->item_id;
            it = it->next_global;
        }

        // 创建明细节点
        DrugItem *new_item = (DrugItem *)malloc(sizeof(DrugItem));
        memset(new_item, 0, sizeof(DrugItem));

        new_item->item_id = max_item_id + 1;
        new_item->do_id = new_do_id;
        new_item->med_id = med_id;
        new_item->quantity = qty;
        new_item->total_price = med->sell_price * qty;
        new_item->total_price = med->sell_price * qty;

        new_item->staff_id = 0;
        new_item->status = 0;
        strcpy(new_item->take_time, "--");

        // 只挂到全局链表，bindDrug会统一绑定next_order/next_patient/next_doctor/next_stuff
        new_item->next_global = sys->item_head;
        sys->item_head = new_item;

        total_amount += new_item->total_price;

        printf("||%-49s||\n", "  添加成功！");
    }

    // 统一绑定所有关系
    bindDrug(sys);

    // ========== 显示药单汇总 ==========
    // 统一宽度为 75 个字符（含边框）
    printf("\n===========================================================================\n");
    printf("|| %-71s ||\n", "                        处 方 单 汇 总");
    printf("||=======================================================================||\n");
    printf("||  药单ID：%-61d ||\n", new_do_id);
    printf("||  开方医生：%-59s ||\n", self->name);
    printf("||  患者：%-63s ||\n", pat->name);
    printf("||  创建时间：%-59s ||\n", new_order->create_time);
    printf("||-----------------------------------------------------------------------||\n");
    printf("||    %-8s | %-18s | %-6s | %-10s | %-10s ||\n",
           "明细ID", "药品名称", "数量", "单价", "小计");
    printf("||    %-8s-%-18s-%-6s-%-10s-%-10s ||\n",
           "--------", "------------------", "------", "----------", "----------");

    // 从药单链表遍历
    DrugItem *item = new_order->item_list;
    while (item) {
        Medicine *med = sys->med_head;
        while (med && med->med_id != item->med_id) med = med->next;
        char *name = med ? med->common_name : "未知";
        float price = med ? med->sell_price : 0.0;

        // 调整占位符宽度，确保右侧 || 闭合
        printf("||    %-8d | %-18s | %-6d | %-10.2f | %-10.2f ||\n",
               item->item_id, name, item->quantity, price, item->total_price);
        item = item->next_order;
    }

    printf("||-----------------------------------------------------------------------||\n");
    printf("||  合计金额：%-58.2f ||\n", total_amount);
    printf("||  状态：%-62s ||\n", "待发药");
    printf("===========================================================================\n");
    saveAllDrugData(sys);
    system("pause");
}


// ========================= 读取医生请假数据（纯读取，格式不改）=========================
Leave* readLeave() {
    FILE* fp = fopen("txt/doctor_leave.txt", "r");
    if (!fp) {
        printf("  【医生请假】数据加载失败\n");
        return NULL;
    }

    Leave *head = NULL, *tail = NULL;
    char buf[512];
    fgets(buf, sizeof(buf), fp);

    while (fgets(buf, sizeof(buf), fp)) {
        Leave* node = (Leave*)malloc(sizeof(Leave));
        if (!node) {
            printf("  【请假记录】节点创建失败\n");
            continue;
        }

        int leave_id, doctor_id;
        int ret = sscanf(buf, "%d %d %s %s %s %s %s %s",
                 &leave_id, &doctor_id,
                 node->name,
                 node->start_date,
                 node->start_time,
                 node->end_date,
                 node->end_time,
                 node->reason);

        if (ret < 8) { 
            free(node); 
            continue; 
        }

        node->leave_id = leave_id;
        node->doctor_id = doctor_id;
        node->next = NULL;
        node->next_doctor = NULL;

        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }

    fclose(fp);
    printf("  【医生请假】数据加载完成\n");
    return head;
}

// 绑定请假记录到医生（无报错版，删除医生后自动忽略无效记录）
void bindLeaveToDoctor(Doctor* doc_head, Leave* leave_head) {
    // 空数据直接返回，不做处理
    if (!doc_head || !leave_head) return;

    // 第一步：先清空所有医生的请假链表
    Doctor* d = doc_head;
    while (d) {
        d->leave_list = NULL;
        d = d->next;
    }

    // 第二步：遍历所有请假记录，绑定到对应医生
    Leave* l = leave_head;
    while (l) {
        Leave* next_leave = l->next; // 先保存下一个节点
        Doctor* target = doc_head;

        // 查找对应医生
        while (target && target->id != l->doctor_id) {
            target = target->next;
        }

        // ? 找到医生：正常绑定
        if (target) {
            l->next_doctor = target->leave_list;
            target->leave_list = l;
        }
        // ? 找不到医生（已被删除）：直接跳过，**不输出任何错误**
        // 完全静默处理，符合管理系统真实逻辑

        l = next_leave;
    }
}
void doctorShowMyLeave(Doctor* self) {
    system("cls");
    printf("=======================================================\n");
    printf("||                 %-6s 医生的请假记录             ||\n", self->name);
    printf("=====================================================================================\n");

    // 直接判断原链表是否为空
    if (!self->leave_list) {
        printf("||                  暂无请假记录！                                                 ||\n");
        printf("=====================================================================================\n");
        system("pause");
        return;
    }

    // 表头（完美对齐）
    printf("|| 请假ID | 工号 | 姓名   | 开始日期   | 开始时间 | 结束日期   | 结束时间 | 原因   ||\n");
    printf("||---------------------------------------------------------------------------------||\n");

    // 直接遍历原链表，不复制、不排序，避免野指针
    Leave *p = self->leave_list;
    while (p) {
        printf("|| %-6d | %-4d | %-6s | %-10s | %-8s | %-10s | %-8s | %-6s ||\n",
               p->leave_id,
               p->doctor_id,
               p->name,
               p->start_date,
               p->start_time,
               p->end_date,
               p->end_time,
               p->reason);
        p = p->next_doctor;
    }

    printf("=====================================================================================\n");
    system("pause");
}

// 初始化医生当日状态（格式已改）
void initDoctorTodayState(AppSystem *sys) {
    if (!sys || !sys->doc_head) return;

    DateTime today;
    getCurrentTime(&today);

    Doctor* d = sys->doc_head;
    while (d) {
        d->state = 1;
        d = d->next;
    }

    if (!sys->leave_head) return;

    int today_num = today.year * 10000 + today.month * 100 + today.day;
    Leave* leave = sys->leave_head;
    while (leave) {
        int y1, m1, d1, y2, m2, d2;
        sscanf(leave->start_date, "%d-%d-%d", &y1, &m1, &d1);
        sscanf(leave->end_date,   "%d-%d-%d", &y2, &m2, &d2);
        int start_num = y1 * 10000 + m1 * 100 + d1;
        int end_num   = y2 * 10000 + m2 * 100 + d2;

        if (today_num >= start_num && today_num <= end_num) {
            Doctor* target = sys->doc_head;
            while (target) {
                if (target->id == leave->doctor_id) {
                    target->state = 0;
                    break;
                }
                target = target->next;
            }
        }
        leave = leave->next;
    }

    FILE* fp = fopen("txt/doctors.txt", "w");
    if (!fp) {
        printf("=====================================================\n");
        printf("||  【错误】保存医生状态失败                        ||\n");
        printf("=====================================================\n");
        return;
    }

    fprintf(fp, "工号 姓名 性别 职称 科室 账号 密码 电话 专长 出诊时间 挂号费 日上限 状态\n");
    Doctor* p = sys->doc_head;
    while (p) {
        fprintf(fp, "%d %s %s %d %d %s %s %s %s %s %d %d %d\n",
            p->id, p->name, p->gender, p->title, p->dept_id,
            p->account, p->password, p->phone, p->major, p->work_time,
            p->fee, p->max_accept, p->state);
        p = p->next;
    }
    fclose(fp);
}
// 自动更新挂号超时状态：已开检查 / 已完成 的患者，永不超时
void autoMarkExpiredReg(AppSystem *sys) {
    if (!sys) return;

    Registration *reg = sys->reg_head;
    DateTime now;
    getCurrentTime(&now);

    while (reg) {
        // ================= 核心修复 =================
        // 只处理：未就诊(1)
        // 已完成(0)、已开检查(2)、已过期 统统跳过！
        if (reg->status != 1) {
            reg = reg->next_global;
            continue;
        }

        // 解析挂号时间
        int y, mon, d, h, m, s;
        sscanf(reg->reg_time, "%d-%d-%d_%d:%d:%d", &y, &mon, &d, &h, &m, &s);

        // 时间转秒数
        long now_sec = now.year * 365 * 86400 + now.month * 30 * 86400 + now.day * 86400
                     + now.hour * 3600 + now.min * 60 + now.sec;

        long reg_sec = y * 365 * 86400 + mon * 30 * 86400 + d * 86400
                     + h * 3600 + m * 60 + s;

        // 超过 1 小时
        if (now_sec - reg_sec > 3600) {
            // 检查是否开过检查，开过则不标记过期
            Consultation *c = sys->consult_head;
            int has_check = 0;

            while (c) {
                if (c->reg_id == reg->reg_id && c->need_check == 1) {
                    has_check = 1;
                    break;
                }
                c = c->next_global;
            }

            // 没开过检查 → 标记超时过期
            if (!has_check) {
                reg->status = 2;  // 超时过期
            }
        }

        reg = reg->next_global;
    }

    saveRegistration(sys->reg_head);
}

