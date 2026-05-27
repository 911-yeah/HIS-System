#include "patient_manager.h"
#include "tool.h"
#include "file.h" 
#include "patient.h"
// ===================== 患者 & 诊疗记录管理 =====================
void adminPatientManager(AppSystem* sys, Department* dept_head)
{
    if (!sys) return;
    int subChoice;

    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||              患者 & 诊疗记录管理                ||\n");
        printf("||=================================================||\n");
        printf("||              1. 查看所有患者信息                ||\n");
        printf("||              2. 患者信息管理(增/删/改)          ||\n");
        printf("||              3. 患者诊疗记录管理(增/删/改)      ||\n");
        printf("||              4. 多维度查询患者                  ||\n");
        printf("||              5. 按时间查询接诊患者              ||\n");
        printf("||              0. 返回上一级菜单                  ||\n");
        printf("=====================================================\n");
        printf("请选择功能：");
        subChoice = putin_int_retry();

        switch (subChoice) {
        case 1:
            // 查看所有患者（原功能直接调用）
            adminShowPatient(sys->pat_head);
            break;

        case 2:
            // 患者信息增删改
            adminPatientEdit(sys);
            break;

        case 3:
            // 诊疗记录增删改
            adminMedicalRecordEdit(sys);
            break;

        case 4:
            // 多维度查询：编号、姓名、科室
            adminPatientSearchMulti(sys, dept_head);
            break;

        case 5:
            // 按时间查询接诊/挂号记录
            adminPatientQueryByTime(sys);
            break;

        case 0:
            //printf("返回上级菜单！\n");
            system("pause");
            return;

        default:
            printf("输入错误，请重新选择！\n");
            system("pause");
        }
    }
}
// 校验性别：只允许 男/女
int check_gender(const char* str) {
    if (strcmp(str, "男") == 0 || strcmp(str, "女") == 0) return 1;
    return 0;
}

// 校验年龄：0-120岁
int check_age(int age) {
    return (age >= 0 && age <= 120);
}

// 校验电话：11位纯数字
int check_phone(const char* str) {
    if (strlen(str) != 11) return 0;
    int i;
    for (i = 0; i < 11; i++) {
        if (!isdigit(str[i])) return 0;
    }
    return 1;
}

// 校验身份证：18位，前17位数字，末位数字或X
int check_idCard(const char* str) {
    if (strlen(str) != 18) return 0;
    int i;
    for (i = 0; i < 17; i++) {
        if (!isdigit(str[i])) return 0;
    }
    if (!isdigit(str[17]) && str[17] != 'X') return 0;
    return 1;
}

// 校验密码：必须是且仅能是 6位纯数字
int check_password(const char* str) {
    if (strlen(str) != 6) return 0; // 长度必须为6
    int i;
    for (i = 0; i < 6; i++) {
        if (!isdigit(str[i])) return 0; // 必须全部是数字
    }
    return 1;
}
// 患者信息管理：增 / 删 / 改
void adminPatientEdit(AppSystem* sys)
{
    if (!sys) return;
    int op;

    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||                患者基本信息管理                 ||\n");
        printf("||=================================================||\n");
        printf("||               1. 新增患者                       ||\n");
        printf("||               2. 修改患者信息                   ||\n");
        printf("||               3. 删除患者                       ||\n");
        printf("||               0. 返回上一级菜单                 ||\n");
        printf("=====================================================\n");
        printf("请选择：");

        op = putin_int_retry();

        // 拦截非法选项：不符合 0-3 则留在本菜单，重新输入
        if (op < 0 || op > 3) {
            printf("\n[错误] 无效选项！请输入 0 到 3 之间的数字。\n");
            system("pause");
            continue;
        }

        if (op == 0) break;

        switch (op) {
        case 1: { // 【精细化新增】
            Patients* newNode = (Patients*)malloc(sizeof(Patients));
            if (!newNode) { printf("内存分配失败！\n"); break; }
            memset(newNode, 0, sizeof(Patients));

            // --- 新增查找最大 ID 的逻辑 ---
            int max_id = 0;
            Patients* temp = sys->pat_head;
            while (temp) {
                if (temp->id > max_id) {
                    max_id = temp->id;
                }
                temp = temp->next;
            }
            printf("\n--- 开始录入新患者 ---\n");
            printf("[系统提示] 当前系统中最大患者 ID 为: %d (建议使用: %d)\n", max_id, max_id + 1);
            printf("请输入新患者ID: ");
            newNode->id = putin_int_retry();

            // ID唯一性检查
            Patients* check = sys->pat_head;
            while (check) {
                if (check->id == newNode->id) {
                    printf("[错误] ID %d 已存在，请更换！\n", newNode->id);
                    break;
                }
                check = check->next;
            }
            if (check) {
                free(newNode); //system("pause"); 
                break;
            }

            printf("姓名: "); scanf("%s", newNode->name);

            // 性别校验
            while (1) {
                printf("性别 (男/女): "); scanf("%s", newNode->gender);
                if (check_gender(newNode->gender)) break;
                printf("[错误] 性别输入不合法，请填“男”或“女”！\n");
            }

            // 年龄校验
            while (1) {
                printf("年龄 (0-120): "); newNode->age = putin_int_retry();
                if (check_age(newNode->age)) break;
                printf("[错误] 年龄范围不合常理！\n");
            }

            // 电话校验
            while (1) {
                printf("电话 (11位数字): "); scanf("%s", newNode->phone);
                if (check_phone(newNode->phone)) break;
                printf("[错误] 电话格式无效，须为11位数字！\n");
            }

            // 身份证校验
            while (1) {
                printf("身份证 (18位): "); scanf("%s", newNode->idCard);
                if (check_idCard(newNode->idCard)) break;
                printf("[错误] 身份证号格式错误！\n");
            }

            // 密码校验：6位纯数字
            while (1) {
                printf("登录密码 (6位纯数字): "); scanf("%s", newNode->password);
                if (check_password(newNode->password)) break;
                printf("[错误] 密码格式不符，必须是6位纯数字！\n");
            }

            // --- 修改为尾插法 ---
            newNode->next = NULL; // 新节点必在末尾，next设为NULL

            if (sys->pat_head == NULL) {
                // 如果链表本身是空的，新节点就是头节点
                sys->pat_head = newNode;
            }
            else {
                // 否则，找到当前的最后一个节点
                Patients* temp = sys->pat_head;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                // 将新节点挂在最后一个节点的后面
                temp->next = newNode;
            }
            savePatients(sys->pat_head);
            printf("\n[成功] 患者 [%s] 的资料已保存。\n", newNode->name);
            break;
        }

        case 2: { // 【精细化修改】
            printf("\n请输入待修改患者ID: ");
            int mid = putin_int_retry();
            Patients* p = sys->pat_head;
            while (p && p->id != mid) p = p->next;

            if (!p) {
                printf("[提示] 未找到 ID 为 %d 的患者。\n", mid);
            }
            else {
                printf("\n--- 编辑模式 (直接回车表示保留当前值) ---\n");

                // 修改姓名 (无需特殊逻辑校验)
                safe_input_str("姓名", p->name, 20);

                // 修改性别
                while (1) {
                    char tmp[10];
                    strcpy(tmp, p->gender);
                    safe_input_str("性别", tmp, 10);
                    if (check_gender(tmp)) {
                        strcpy(p->gender, tmp);
                        break;
                    }
                    printf("[错误] 格式不符！只能填“男”或“女”。\n");
                }

                // 修改年龄
                while (1) {
                    int tmp_age = p->age;
                    safe_input_int("年龄", &tmp_age);
                    if (check_age(tmp_age)) {
                        p->age = tmp_age;
                        break;
                    }
                    printf("[错误] 年龄数值不合法！\n");
                }

                // 修改电话
                while (1) {
                    char tmp_ph[20];
                    strcpy(tmp_ph, p->phone);
                    safe_input_str("联系电话", tmp_ph, 20);
                    if (check_phone(tmp_ph)) {
                        strcpy(p->phone, tmp_ph);
                        break;
                    }
                    printf("[错误] 电话必须为11位数字！\n");
                }

                // 修改身份证
                while (1) {
                    char tmp_id[20];
                    strcpy(tmp_id, p->idCard);
                    safe_input_str("身份证号", tmp_id, 20);
                    if (check_idCard(tmp_id)) {
                        strcpy(p->idCard, tmp_id);
                        break;
                    }
                    printf("[错误] 身份证长度或格式有误！\n");
                }

                // 修改密码：6位纯数字
                while (1) {
                    char tmp_pwd[20];
                    strcpy(tmp_pwd, p->password);
                    safe_input_str("登录密码", tmp_pwd, 20);
                    if (check_password(tmp_pwd)) {
                        strcpy(p->password, tmp_pwd);
                        break;
                    }
                    printf("[错误] 密码必须是6位纯数字！\n");
                }

                savePatients(sys->pat_head);
                printf("\n[成功] 修改 \n");
            }
            break;
        }

        case 3: { // 【删除】
            printf("\n请输入要删除的患者ID: ");
            int did = putin_int_retry();

            Patients* cur = sys->pat_head, * pre = NULL;
            while (cur && cur->id != did) {
                pre = cur;
                cur = cur->next;
            }

            if (!cur) {
                printf("[提示] 患者 ID 不存在。\n");
            }
            else {
                printf("\n[警告] 确认删除患者 [%s]？\n", cur->name);
                printf("请输入该患者的ID [%d] 确认执行: ", cur->id);
                if (putin_int_retry() == cur->id) {
                    if (!pre) sys->pat_head = cur->next;
                    else pre->next = cur->next;
                    free(cur);
                    savePatients(sys->pat_head);
                    //printf("[成功] 记录已移除。\n");
                }
                else {
                    printf("[中止] ID校验失败，操作取消。\n");
                }
            }
            break;
        }
        }
        system("pause");
    }
}

// 诊疗记录增删改
void adminMedicalRecordEdit(AppSystem* sys)
{
    if (!sys || !sys->pat_head) {
        printf("\n[系统错误] 数据未加载或暂无患者信息！\n");
        system("pause");
        return;
    }

    printf("\n请输入要操作的患者ID: ");
    int pid = putin_int_retry();

    // 容错 1：定位患者并校验
    Patients* p = sys->pat_head;
    while (p && p->id != pid) p = p->next;

    if (!p) {
        printf("[错误] 未找到ID为 %d 的患者，请检查输入。\n", pid);
        system("pause");
        return;
    }

    int mainChoice;
    while (1) {
        system("cls");
        printf("=====================================================\n");
        // 标题行包含中文和变量，%-10s 和 %-6d 配合左右空格确保 || 能够对齐
        printf("||     管理 患者 %-8s ID:%-3d 的诊疗档案        ||\n", p->name, p->id);
        printf("||=================================================||\n");
        printf("||               1. 挂号记录管理                   ||\n");
        printf("||               2. 问诊记录管理                   ||\n");
        printf("||               3. 检查记录管理                   ||\n");
        printf("||               4. 住院记录管理                   ||\n");
        printf("||-------------------------------------------------||\n");
        printf("||               0. 返回上一级                     ||\n");
        printf("=====================================================\n");
        printf("请选择分类：");

        mainChoice = putin_int_retry();

        if (mainChoice == 0) break; // 只有输入0才退出

        switch (mainChoice) {
        case 1: manageRegistration(sys, p); break;
        case 2: manageConsultation(sys, p); break;
        case 3: manageExamination(sys, p); break;
        case 4: manageHospitalization(sys, p); break;
        default:
            printf("\n[错误] 无效选项，请重新输入！\n");
            system("pause");
        }
    }
}
void manageRegistration(AppSystem* sys, Patients* p) {
    if (!sys || !p) return;

    while (1) {
        system("cls");
        printf("============================ [%s] 的挂号记录管理 =============================\n", p->name);

        // --- 1. 列表展示：一目了然 ---
        Registration* curr = p->reg_list;
        if (!curr) {
            printf("\n  [提示] 该患者目前没有任何挂号记录。\n\n");
        }
        else {
            printf("%-4s %-8s %-10s %-12s %-8s %-18s  %-8s %-8s\n",
                "序号", "挂号ID", "科室ID", "医生姓名", "费用", "预约/挂号时间", "状态", "模式");
            printf("--------------------------------------------------------------------------------\n");

            int idx = 1;
            while (curr) {
                char* status_txt = (curr->status == 1) ? "待诊" : (curr->status == 0 ? "完成" : "取消");
                char* mode_txt = (curr->reg_mode == 1) ? "预约" : "现场";

                printf("[%-2d] %-8d %-10d %-12s %-8.1f %-18s %-8s %-8s\n",
                    idx++, curr->reg_id, curr->dept_id, curr->doctor_name,
                    curr->reg_fee, curr->reg_time, status_txt, mode_txt);

                curr = curr->next_patient;
            }
        }

        printf("================================================================================\n");
        printf("  1. 代办挂号  2. 修改信息  3. 删除记录  0. 返回\n");
        printf("================================================================================\n");
        printf("请选择操作：");
        int op = putin_int_retry();

        if (op == 0) break;

        // --- 2. 新增逻辑：直接调用你的患者挂号函数 ---
        if (op == 1) {
            // 直接复用你写的联动选择、请假检查、时间计算逻辑
            patientAddReg(sys, p);
        }

        // --- 3. 修改逻辑：支持序号选择 + 回车跳过 ---
        else if (op == 2) {
            if (!p->reg_list) { printf("没有可修改的记录！\n"); system("pause"); continue; }

            printf("请输入要修改的 [序号] (输入0返回): ");
            int targetIdx = putin_int_retry();
			// 容错判断：如果用户输入0，直接跳回主循环
            if (targetIdx == 0) continue;
            // 容错判断：如果输入负数，提示错误
            if (targetIdx < 0) { printf("序号无效！\n"); system("pause"); continue; }
            // 1. 定位要修改的挂号单
            Registration* t = p->reg_list;
            int curIdx = 1;
            while (t && curIdx < targetIdx) { t = t->next_patient; curIdx++; }

            if (t) {
                printf("\n>>>>>> 正在修改挂号单 [ID: %d] <<<<<<\n", t->reg_id);

                // --- 核心优化：联动重选医生 ---
                printf("是否需要重新选择医生/科室？(1-是, 0-跳过): ");
                int redo = 0;
                safe_input_int("", &redo); // 支持回车跳过，默认0

                if (redo == 1) {
                    // 第一步：列出所有科室
                    printf("\n--- 可选科室 ---\n");
                    Department* d = sys->dept_head;
                    while (d) {
                        printf("  [%d] %s\n", d->dept_id, d->dept_name);
                        d = d->next;
                    }
                    printf("请选择新科室ID: ");
                    int new_dept_id = putin_int_retry();

                    // 查找科室
                    Department* target_d = sys->dept_head;
                    while (target_d && target_d->dept_id != new_dept_id) target_d = target_d->next;

                    if (target_d) {
                        // 第二步：列出该科室医生
                        printf("\n--- [%s] 医生列表 ---\n", target_d->dept_name);
                        Doctor* doc = target_d->doctor_list;
                        if (!doc) {
                            printf("该科室暂无医生，无法重选！\n");
                        }
                        else {
                            while (doc) {
                                printf("  工号:%-5d 姓名:%-10s 费用:%.1f\n", doc->id, doc->name, (float)doc->fee);
                                doc = doc->next_dept;
                            }
                            printf("请选择新医生工号: ");
                            int new_doc_id = putin_int_retry();

                            // 查找医生并更新
                            Doctor* target_doc = target_d->doctor_list;
                            while (target_doc && target_doc->id != new_doc_id) target_doc = target_doc->next_dept;

                            if (target_doc) {
                                // 【全自动联动更新】
                                t->dept_id = target_d->dept_id;      // 更新科室ID
                                t->doctor_id = target_doc->id;      // 更新医生ID
                                strcpy(t->doctor_name, target_doc->name); // 更新医生姓名
                                t->reg_fee = (float)target_doc->fee; // 更新对应的挂号费
                                printf(">> 医生及费用信息已更新！\n");
                            }
                            else printf("无效医生工号，已取消医生修改。\n");
                        }
                    }
                    else printf("无效科室ID，已取消医生修改。\n");
                }

                // --- 其他字段：回车跳过 ---
                printf("\n当前挂号模式: %s (0-现场, 1-预约)\n", (t->reg_mode == 1 ? "预约" : "现场"));
                safe_input_int("输入新模式", &t->reg_mode);

                printf("当前状态: %d (1-待诊, 0-完成, -1-取消)\n", t->status);
                safe_input_int("输入新状态", &t->status);

                // --- 保存同步 ---
                saveRegistration(sys->reg_head);
                printf("\n[成功] 挂号信息已修改并保存。\n");

            }
            else {
                printf("[错误] 找不到该序号对应的记录。\n");
            }
            system("pause");
        }

        // --- 4. 删除逻辑：彻底从两个链表及文件中移除 ---
        else if (op == 3) {
            if (!p->reg_list) { printf("没有可删除的记录！\n"); system("pause"); continue; }

            printf("请输入要删除的 [序号] (输入0返回): ");
            int targetIdx = putin_int_retry();
			if (targetIdx == 0) continue;
			if (targetIdx < 0) { printf("序号无效！\n"); system("pause"); continue; }
            Registration* target = p->reg_list, * prev_p = NULL;
            int curIdx = 1;
            // A. 在患者私有链表中定位
            while (target && curIdx < targetIdx) {
                prev_p = target;
                target = target->next_patient;
                curIdx++;
            }

            if (target) {
                int delID = target->reg_id;
                printf("确定要删除挂号单 [ID: %d] 吗？(1-确认, 0-取消): ", delID);
                if (putin_int_retry() == 1) {
                    // 1. 从患者个人链表摘除
                    if (prev_p) prev_p->next_patient = target->next_patient;
                    else p->reg_list = target->next_patient;

                    // 2. 从系统全局链表 (sys->reg_head) 摘除
                    Registration* g_curr = sys->reg_head, * g_prev = NULL;
                    while (g_curr) {
                        if (g_curr->reg_id == delID) {
                            if (g_prev) g_prev->next_global = g_curr->next_global;
                            else sys->reg_head = g_curr->next_global;
                            break;
                        }
                        g_prev = g_curr;
                        g_curr = g_curr->next_global;
                    }

                    free(target); // 释放内存
                    saveRegistration(sys->reg_head); // 同步到物理文件
                    printf("删除成功！\n");
                }
            }
            else {
                printf("[错误] 序号无效。\n");
            }
            system("pause");
        }
    }
}
int getMaxConsultID(AppSystem* sys) {
    int max_id = 0;
    Consultation* curr = sys->consult_head;

    while (curr) {
        if (curr->consult_id > max_id) {
            max_id = curr->consult_id;
        }
        curr = curr->next_global;
    }

    return max_id;
}
const char* getDeptName(int dept_id) {
    switch (dept_id) {
    case 1: return "内科";
    case 2: return "外科";
    case 3: return "妇产科";
    case 4: return "儿科";
    case 5: return "骨科";
    case 6: return "眼科";
    case 7: return "耳鼻喉科";
    case 8: return "皮肤科";
    case 9: return "口腔科";
    case 10: return "精神科";
    case 11: return "传染科";
    case 12: return "康复科";
    case 13: return "急诊科";
    case 14: return "检验科";
    case 15: return "影像科";
    default: return "未知科室";
    }
}
void manageConsultation(AppSystem* sys, Patients* p) {
    if (!sys || !p) return;

    while (1) {
        system("cls");
        printf("=============================== [%s] 的问诊记录管理 ===============================\n", p->name);

        // --- 1. 列表展示：一目了然 ---
        Consultation* curr = p->consult_list;
        if (!curr) {
            printf("\n  [提示] 暂无问诊记录。请先完成挂号后，由医生进行诊断。\n\n");
        }
        else {
            printf("%-4s %-10s %-12s %-15s %-20s %-12s\n",
                "序号", "问诊ID", "主治医生", "症状描述", "诊断结果", "问诊日期");
            printf("-------------------------------------------------------------------------------------\n");
            int idx = 1;
            while (curr) {
                printf("[%-2d] %-10d %-12s %-15s %-20s %-12s\n",
                    idx++, curr->consult_id, curr->doctor_name,
                    curr->symptom, curr->diagnosis, curr->consult_time);
                curr = curr->next_patient;
            }
        }

        printf("=====================================================================================\n");
        printf("1. 新增问诊   2. 修改诊断   3. 删除记录   0. 返回\n");
        printf("=====================================================================================\n");
        printf("请选择操作：");
        int op = putin_int_retry();
        if (op == 0) break;

        // --- 2. 新增问诊 (联动挂号单) ---
        if (op == 1) {
            // A. 展示该患者所有“待诊”的挂号单供选择
            printf("\n--- 请选择待处理的挂号单 (输入 0 取消并返回) ---\n");
            Registration* reg_ptr = p->reg_list;
            int valid_reg_count = 0;
            Registration* valid_regs[50]; // 临时存储待诊挂号单指针

            while (reg_ptr) {
                if (reg_ptr->status == 1) { // 1 表示待诊
                    valid_regs[++valid_reg_count] = reg_ptr;
                    printf("  [%d] 挂号ID:%-8d 科室:%-10s 医生:%-10s 时间:%-15s\n",
                        valid_reg_count,
                        reg_ptr->reg_id,
                        getDeptName(reg_ptr->dept_id),
                        reg_ptr->doctor_name,
                        reg_ptr->reg_time);
                }
                reg_ptr = reg_ptr->next_patient;
            }

            if (valid_reg_count == 0) {
                printf("\n[提示] 该患者目前没有“待诊”状态的挂号单，请先去挂号！\n");
                system("pause"); continue;
            }

            printf("\n请选择挂号单序号: ");
            int sel = putin_int_retry();
            if (sel == 0) continue; // 0键返回
            if (sel < 1 || sel > valid_reg_count) {
                printf("选择无效！\n"); system("pause"); continue;
            }

            Registration* target_reg = valid_regs[sel];

            // B. 创建问诊节点并自动继承数据
            Consultation* n = (Consultation*)malloc(sizeof(Consultation));
            memset(n, 0, sizeof(Consultation));

            // 自动继承字段
            n->consult_id = getMaxConsultID(sys) + 1;
            n->reg_id = target_reg->reg_id;
            n->patient_id = p->id;
            n->doctor_id = target_reg->doctor_id;
            n->dept_id = target_reg->dept_id;
            strcpy(n->doctor_name, target_reg->doctor_name);

            // 自动获取当前日期
            DateTime dt;
            getCurrentTime(&dt);
            sprintf(n->consult_time, "%04d-%02d-%02d %02d:%02d:%02d", 
            dt.year, dt.month, dt.day, dt.hour, dt.min, dt.sec);

            // C. 手动输入诊疗核心信息
            printf("请输入患者主诉(症状): ");
            scanf("%s", n->symptom);
            printf("请输入初步诊断结果: ");
            scanf("%s", n->diagnosis);
            printf("请输入医嘱/建议: ");
            scanf("%s", n->advice);

            // D. 【关键补全】给缺失字段赋初值，防止 TXT 塌陷
            n->need_check = 0;
            strcpy(n->check_item, "无");
            strcpy(n->check_result, "无");
            n->status = 1;

            // --- 挂载到个人链表尾部 ---
            if (!p->consult_list) {
                p->consult_list = n;
            }
            else {
                Consultation* temp = p->consult_list;
                while (temp->next_patient) temp = temp->next_patient;
                temp->next_patient = n;
            }
			
			// 2. 【关键修正】挂载到系统全局链表
			n->next_global = NULL; // 确保新节点末尾为空
			if (!sys->consult_head) {
			    sys->consult_head = n;
			} else {
			    Consultation* g_temp = sys->consult_head;
			    while (g_temp->next_global) g_temp = g_temp->next_global;
			    g_temp->next_global = n;
			}
            // E. 【逻辑闭环】将对应的挂号单设为“已完成(0)”
            target_reg->status = 0;

            // 保存数据
            saveConsultation(sys->consult_head);
            saveRegistration(sys->reg_head); // 因为改了挂号单状态，所以挂号文件也要存一次

            printf("\n[成功] 问诊记录已生成，挂号单 ID:%d 已核销。\n", target_reg->reg_id);
            system("pause");
        }

        // --- 3. 修改问诊 (回车跳过) ---
        else if (op == 2) {
            if (!p->consult_list) { printf("没有记录可改！\n"); system("pause"); continue; }
            printf("请输入修改序号(输入 0 返回): ");
            int tidx = putin_int_retry();
            if (tidx == 0) continue; // 容错判断
            Consultation* t = p->consult_list;
            int cIdx = 1;
            while (t && cIdx < tidx) { t = t->next_patient; cIdx++; }

            if (t) {
                printf("\n--- 修改诊疗信息 (回车跳过) ---\n");
                printf("当前症状: %s\n", t->symptom);
                safe_input_str("新症状描述", t->symptom, 100);

                printf("当前诊断: %s\n", t->diagnosis);
                safe_input_str("新诊断结果", t->diagnosis, 100);

                saveConsultation(sys->consult_head);
                printf("修改已保存。\n");
            }
            else printf("无效序号！\n");
            system("pause");
        }

        // --- 4. 删除问诊 (彻底删除) ---
        else if (op == 3) {
            if (!p->consult_list) {
                printf("没有记录可删！\n");
                system("pause");
                continue;
            }

            printf("请输入删除序号(输入 0 返回): ");
            int tidx = putin_int_retry();
            if (tidx == 0) continue; // 容错判断

            Consultation* target = p->consult_list, * prev_p = NULL;
            int cIdx = 1;

            while (target && cIdx < tidx) {
                prev_p = target;
                target = target->next_patient;
                cIdx++;
            }

            if (target) {
                // 第一层确认：展示详细信息
                printf("\n====== 即将删除以下问诊记录 ======\n");
                printf("问诊ID: %d\n", target->consult_id);
                printf("医生: %s\n", target->doctor_name);
                printf("症状: %s\n", target->symptom);
                printf("诊断: %s\n", target->diagnosis);
                printf("时间: %s\n", target->consult_time);
                printf("==================================\n");

                // ? 第二层确认：手动输入确认
                printf(" 确认删除请输入 [Y/y]，否则取消：");
                char confirm;
                scanf(" %c", &confirm);

                if (confirm != 'Y' && confirm != 'y') {
                    printf("已取消删除。\n");
                    system("pause");
                    continue;
                }

                int delID = target->consult_id;

                // 从个人链表摘除
                if (prev_p)
                    prev_p->next_patient = target->next_patient;
                else
                    p->consult_list = target->next_patient;

                // 从全局链表摘除
                Consultation* g = sys->consult_head, * g_prev = NULL;
                while (g) {
                    if (g->consult_id == delID) {
                        if (g_prev)
                            g_prev->next_global = g->next_global;
                        else
                            sys->consult_head = g->next_global;
                        break;
                    }
                    g_prev = g;
                    g = g->next_global;
                }

                free(target);
                saveConsultation(sys->consult_head);

                printf(" 问诊记录 [ID:%d] 已彻底删除。\n", delID);
            }
            else {
                printf("序号无效！\n");
            }

            system("pause");
        }
    }
}
// 辅助函数：根据 ID 查找医生姓名
char* getDocNameById(AppSystem* sys, int docId) {
    Doctor* d = sys->doc_head;
    while (d) {
        if (d->id == docId) return d->name;
        d = d->next;
    }
    return "未知医生";
}
void manageExamination(AppSystem* sys, Patients* p) {
    if (!sys || !p) return;

    while (1) {
        system("cls");
        printf("============================= [%s] 的检查记录管理 =============================\n", p->name);

        // --- 1. 列表展示 ---
        Examination* curr = p->exam_list;
        if (!curr) {
            printf("\n  [提示] 暂无检查记录。\n\n");
        }
        else {
            printf("%-4s %-8s %-15s %-12s %-8s %-20s %-10s\n",
                "序号", "检查ID", "检查项目", "开具医生", "费用", "日期", "状态");
            printf("---------------------------------------------------------------------------------\n");
            int idx = 1;
            while (curr) {
                char* status_txt = (curr->status == 1) ? "已出结果" : "待检查";
                char* d_name = getDocNameById(sys, curr->doctor_id);
                if (!d_name) d_name = "未知医生";

                printf("[%-2d] %-8d %-15s %-12s %-8.1f %-20s %-10s\n",
                    idx++, curr->exam_id, curr->exam_type,
                    d_name, curr->exam_fee, curr->exam_time, status_txt);
                curr = curr->next_patient;
            }
        }

        printf("=================================================================================\n");
        printf("1. 新增检查  2. 录入/修改结果  3. 删除检查记录  0. 返回\n");
        printf("=================================================================================\n");
        printf("选择操作：");
        int op = putin_int_retry();
        if (op == 0) break;

        // --- 2. 新增检查 ---
        if (op == 1) {
            if (!p->consult_list) {
                printf("[错误] 该患者尚无问诊记录，无法开具检查！\n");
                system("pause"); continue;
            }

            printf("\n--- 请选择关联的问诊记录 ---\n");
            Consultation* c_ptr = p->consult_list;
            int c_count = 0;
            while (c_ptr) {
                printf("  [%d] 问诊ID:%d | 诊断建议:%s | 医生:%s\n",
                    ++c_count, c_ptr->consult_id, c_ptr->diagnosis, c_ptr->doctor_name);
                c_ptr = c_ptr->next_patient;
            }
            printf("请选择序号 (0-返回): ");
            int c_sel = putin_int_retry();
            if (c_sel == 0) continue;
            c_ptr = p->consult_list;
            int i;
            for (i = 1; i < c_sel && c_ptr; i++) c_ptr = c_ptr->next_patient;
            if (!c_ptr) { printf("无效选择！\n"); system("pause"); continue; }

            printf("\n--- 系统可选检查项目 ---\n");
            CheckItem* ci = sys->check_item_head;
            if (!ci) { printf("系统未检测到检查项目配置！\n"); system("pause"); continue; }
            while (ci) {
                printf("  ID:%-3d 项目:%-12s 费用:%.1f 元\n", ci->check_id, ci->name, ci->fee);
                ci = ci->next;
            }
            printf("请输入选取的项目ID: ");
            int sel_id = putin_int_retry();
            CheckItem* target_ci = sys->check_item_head;
            while (target_ci && target_ci->check_id != sel_id) target_ci = target_ci->next;

            if (target_ci) {
                Examination* n = (Examination*)malloc(sizeof(Examination));
                if (!n) {
                    printf("内存分配失败！\n");
                    system("pause");
                    continue;
                }
                memset(n, 0, sizeof(Examination));

                int max_id = 0;
                Examination* temp_g = sys->exam_head;
                while (temp_g) {
                    if (temp_g->exam_id > max_id) max_id = temp_g->exam_id;
                    temp_g = temp_g->next_global;
                }
                n->exam_id = max_id + 1;
                
				n->reg_id=c_ptr->reg_id; 
                n->patient_id = p->id;
                n->consult_id = c_ptr->consult_id;
                n->doctor_id = c_ptr->doctor_id;
                
                strcpy(n->exam_type, target_ci->name);
                n->exam_fee = target_ci->fee;
				 
				// 3. 【分配医务人员】查找对应科室的医务人员
                n->staff_id = 1; // 默认值
                MedicalStaff* ms = sys->staff_head;
                while(ms) {
                    if(ms->dept_id == target_ci->dept_id) { // 匹配项目所属科室
                        n->staff_id = ms->id;
                        break;
                    }
                    ms = ms->next;
                }
                DateTime dt;
                getCurrentTime(&dt);
                sprintf(n->create_time, "%04d-%02d-%02d_%02d:%02d:00",
                    dt.year, dt.month, dt.day, dt.hour, dt.min);
                strcpy(n->exam_time, "0000-00-00_00:00:00");
                n->status = 0;
                strcpy(n->exam_result, "待录入");

                // 全局链表
                if (!sys->exam_head) {
                    sys->exam_head = n;
                }
                else {
                    Examination* last_g = sys->exam_head;
                    while (last_g->next_global) last_g = last_g->next_global;
                    last_g->next_global = n;
                }

                // 患者链表
                if (!p->exam_list) {
                    p->exam_list = n;
                }
                else {
                    Examination* last_p = p->exam_list;
                    while (last_p->next_patient) last_p = last_p->next_patient;
                    last_p->next_patient = n;
                }

                Consultation* c_curr = sys->consult_head;
                int found_consult = 0;
                while (c_curr) {
                    if (c_curr->consult_id == n->consult_id) {
                        c_curr->need_check = 1;
                        strcpy(c_curr->check_item, n->exam_type);
                        strcpy(c_curr->check_result, "无");
                        c_curr->status = 1;
                        found_consult = 1;
                        break;
                    }
                    c_curr = c_curr->next_global;
                }

                if (found_consult) {
                    saveExamination(sys->exam_head);
                    saveConsultation(sys->consult_head);
                    printf("\n[成功] 检查已开具，问诊记录已同步更新并保存！\n");
                }
                else {
                    saveExamination(sys->exam_head);
                    printf("\n[警告] 检查已创建，但未找到对应问诊记录！\n");
                }
            }
            else {
                printf("项目ID无效。\n");
            }
            system("pause");
        }

        // --- 3. 录入/修改结果 ---
        else if (op == 2) {
            printf("请输入要操作的 [序号] (输入 0 返回): ");
            int tidx = putin_int_retry();
            if (tidx == 0) continue;
            Examination* t = p->exam_list;
            int curIdx = 1;
            while (t && curIdx < tidx) { t = t->next_patient; curIdx++; }

            if (t) {
                printf("\n--- 录入检查报告 (项目: %s) ---\n", t->exam_type);
                printf("当前结果: %s\n", (t->status == 0 ? "未出" : t->exam_result));
                printf("请输入新的检查结论: ");
                getchar();
                fgets(t->exam_result, sizeof(t->exam_result), stdin);
                t->exam_result[strcspn(t->exam_result, "\n")] = 0;
                t->status = 1;

                saveExamination(sys->exam_head);
                printf("报告已保存。\n");
            }
            else printf("无效序号！\n");
            system("pause");
        }

        // --- 4. 删除检查 ---
        else if (op == 3) {
            printf("请输入要删除的 [序号] (输入 0 返回): ");
            int tidx = putin_int_retry();
            if (tidx == 0) continue;
            Examination* target = p->exam_list, * prev_p = NULL;
            int curIdx = 1;
            while (target && curIdx < tidx) { prev_p = target; target = target->next_patient; curIdx++; }

            if (target) {
                printf("[警告] 确定要删除该记录吗？(ID: %d, 项目: %s)\n", target->exam_id, target->exam_type);
                printf("输入 'Y/y' 确认删除，其他键取消: ");
                char confirm[10];
                scanf("%s", confirm);
                if (strcmp(confirm, "Y") != 0 && strcmp(confirm, "y") != 0) {
                    printf("操作已取消。\n");
                    system("pause");
                    continue;
                }
                int delID = target->exam_id;

                // 删除患者链表
                if (prev_p) prev_p->next_patient = target->next_patient;
                else p->exam_list = target->next_patient;

                // 删除全局链表
                Examination* g = sys->exam_head, * g_prev = NULL;
                while (g) {
                    if (g->exam_id == delID) {
                        if (g_prev) g_prev->next_global = g->next_global;
                        else sys->exam_head = g->next_global;
                        break;
                    }
                    g_prev = g; g = g->next_global;
                }

                // 同步恢复问诊状态 已改成赋值为"无"
                Consultation* c = sys->consult_head;
                while (c) {
                    if (c->consult_id == target->consult_id) {
                        c->need_check = 0;
                        strcpy(c->check_item, "无");
                        strcpy(c->check_result, "无");
                        c->status = 1;
                        break;
                    }
                    c = c->next_global;
                }
                saveConsultation(sys->consult_head);

                free(target);
                saveExamination(sys->exam_head);
                printf("检查记录已彻底移除。\n");
            }
            else printf("无效序号！\n");
            system("pause");
        }
    }
}

// 校验床位是否被占用的辅助函数
int isBedOccupied(AppSystem* sys, const char* room_no, const char* bed_no) {
    Hospitalization* h = sys->hosp_head;
    while (h) {
        // 匹配房号和床位号，且状态为 1 (在院)
        if (strcmp(h->room_no, room_no) == 0 && strcmp(h->bed_no, bed_no) == 0 && h->status == 1) {
            return 1;
        }
        h = h->next_global;
    }
    return 0;
}
 
void manageHospitalization(AppSystem* sys, Patients* p) {
    int i;
    if (!sys || !p) return;

    while (1) {
        system("cls");
        printf("=========================== [%s] 的住院业务管理 ===========================\n", p->name);

        // --- 1. 列表展示 (状态对应 TXT：2-在院, 3-已出院) ---
        Hospitalization* curr = p->hosp_list;
        if (!curr) {
            printf("\n  [提示] 该患者目前没有住院记录。\n\n");
        }
        else {
            printf("  %-4s %-8s %-10s %-10s %-20s %-8s\n",
                "序号", "记录ID", "病房ID", "床位号", "入院时间", "状态");
            printf("----------------------------------------------------------------------------\n");
            int idx = 1;
            while (curr) {
                char* status_txt = (curr->status == 2) ? "在院" : "已出院";
                printf("  [%-2d] %-8d %-10s %-10s %-20s %-8s\n",
                    idx++, curr->hosp_id, curr->room_no, curr->bed_no,
                    curr->in_time, status_txt);
                curr = curr->next_patient;
            }
        }

        printf("============================================================================\n");
        printf("  1. 办理入院   2. 办理出院   3. 删除记录   0. 返回\n");
        printf("============================================================================\n");
        printf("选择操作：");
        int op = putin_int_retry();
        if (op == 0) break;

        // --- 2. 办理入院 (增强容错与返回逻辑) ---
        if (op == 1) {
            Hospitalization* check = p->hosp_list;
            int already_in = 0;
            while (check) { if (check->status == 2) already_in = 1; check = check->next_patient; }
            if (already_in) {
                printf("\n[拒绝] 该患者当前已在院，请勿重复办理。\n");
                system("pause"); continue;
            }
			
			// B. 问诊记录校验 (核心：无问诊不安排住院)
		    printf("\n--- 检索患者问诊记录 ---\n");
		    Consultation* c_curr = p->consult_list;
		    Consultation* c_temp[50];
		    int c_count = 0;
		    while (c_curr) {
		        // 只有未住院或已出院的问诊记录可以作为来源
		        printf("  [%d] 问诊ID:%-4d 医生:%-8s 诊断:%s\n", 
		               c_count + 1, c_curr->consult_id, c_curr->doctor_name, c_curr->diagnosis);
		        c_temp[c_count++] = c_curr;
		        c_curr = c_curr->next_patient;
		    }
		
		    if (c_count == 0) {
		        printf("[拒绝] 未找到该患者的问诊记录。请先进行门诊看诊，再申请住院。\n");
		        system("pause"); continue;
		    }
		
		    printf("选择序号 (0-返回): ");
            int sel_c = putin_int_retry();
            if (sel_c == 0) continue;
		    if (sel_c < 1 || sel_c > c_count) continue;
		    Consultation* target_c = c_temp[sel_c - 1];
		    int target_dept = target_c->dept_id; // 确定科室
		    // C. 确定医生与医务人员
		    // 1. 医生：直接使用问诊单上的医生
		    Doctor* target_doc = NULL;
		    Doctor* d_ptr = sys->doc_head;
		    while (d_ptr) {
		        if (d_ptr->id == target_c->doctor_id) { target_doc = d_ptr; break; }
		        d_ptr = d_ptr->next;
		    }
		
		    // 2. 医务人员：自动安排该科室的第一个医务人员
		    MedicalStaff* target_staff = NULL;
		    MedicalStaff* s_ptr = sys->staff_head;
		    while (s_ptr) {
		        if (s_ptr->dept_id == target_dept) { target_staff = s_ptr; break; }
		        s_ptr = s_ptr->next;
		    }
		
		    if (!target_doc || !target_staff) {
		        printf("[系统错误] 无法找到对应的医生或科室医护配置，请联系管理员。\n");
		        system("pause"); continue;
		    }
	
            Ward* target_w = NULL;
            while (1) {
                printf("\n--- 请选择病房 (输入 0 返回) ---\n");
                Ward* w = sys->ward_head;
                int w_count = 0;
                Ward* w_temp[100];
                while (w && w_count < 100) {
                    printf("  [%d] %-15s (ID:%-3d) 价格:%-6.1f/天 \n",
                        w_count + 1, w->ward_name, w->ward_id, w->bed_price, w->used_bed, w->total_bed);
                    w_temp[w_count++] = w;
                    w = w->next;
                }

                printf("请选择病房序号: ");
                int sel_w = putin_int_retry();
                if (sel_w == 0) break; // 返回上一级
                if (sel_w < 1 || sel_w > w_count) {
                    printf("[错误] 序号超出范围，请重新选择。\n"); continue;
                }
                target_w = w_temp[sel_w - 1];
                break;
            }
            if (!target_w) continue; // 如果选了0，回到主循环

            // B. 选择床位
            Bed* target_b = NULL;
            while (1) {
                printf("\n--- [%s] 空闲床位列表 (输入 0 返回) ---\n", target_w->ward_name);
                Bed* b = target_w->bed_list;
                int b_count = 0;
                Bed* b_temp[100];
                while (b && b_count < 100) {
                    if (b->status == 1) { // 状态校验：只显示空闲
                        printf("  [%d] 床位号: %s\n", b_count + 1, b->bed_no);
                        b_temp[b_count++] = b;
                    }
                    b = b->next_ward;
                }

                if (b_count == 0) {
                    printf("[提示] 该病房已满。按任意键重新选择病房...\n");
                    system("pause"); break;
                }

                printf("请选择床位序号: ");
                int sel_b = putin_int_retry();
                if (sel_b == 0) break;
                if (sel_b < 1 || sel_b > b_count) {
                    printf("[错误] 无效床位序号。\n"); continue;
                }
                target_b = b_temp[sel_b - 1];

                // 二次核心校验：防止数据不同步
                if (target_b->status != 1) {
                    printf("[冲突] 该床位刚刚被占用，请刷新重试。\n");
                    system("pause"); continue;
                }
                break;
            }
            if (!target_b) continue;

            // C. 成功办理逻辑
            Hospitalization* n = (Hospitalization*)malloc(sizeof(Hospitalization));
            memset(n, 0, sizeof(Hospitalization));

            // 自动递增 ID
            int max_id = 0;
            Hospitalization* th = sys->hosp_head;
            while (th) { if (th->hosp_id > max_id) max_id = th->hosp_id; th = th->next_global; }

            n->hosp_id = max_id + 1;
            n->patient_id = p->id;
            n->consult_id = target_c->consult_id; // 关联问诊ID
            n->doctor_id = target_doc->id;        // 继承问诊医生
            n->dept_id = target_w->dept_id;
            
            sprintf(n->room_no, "%d", target_w->ward_id);
            strcpy(n->bed_no, target_b->bed_no);   
            n->hosp_fee = target_w->bed_price;
            n->status = 2; 
    
		    n->staff_id = target_staff->id;      // 强制指派医护
		    
		    sprintf(n->room_no, "%d", target_w->ward_id);
		    strcpy(n->bed_no, target_b->bed_no);
		    n->hosp_fee = target_w->bed_price;
		    n->status = 2; // 在院

            DateTime dt;
            getCurrentTime(&dt);
            sprintf(n->in_time, "%04d-%02d-%02d_%02d:%02d", dt.year, dt.month, dt.day, dt.hour, dt.min);
            strcpy(n->out_time, "0000-00-00_00:00"); // 占位符

            // D. 状态同步与持久化
            target_b->status = 2;
            target_b->patient_id = p->id;
            target_w->used_bed++;

            // 尾插法
            if (!sys->hosp_head) sys->hosp_head = n;
            else {
                Hospitalization* lg = sys->hosp_head;
                while (lg->next_global) lg = lg->next_global;
                lg->next_global = n;
            }
            if (!p->hosp_list) p->hosp_list = n;
            else {
                Hospitalization* lp = p->hosp_list;
                while (lp->next_patient) lp = lp->next_patient;
                lp->next_patient = n;
            }
			if (!target_doc->hosp_list) target_doc->hosp_list = n;
			else {
			    Hospitalization* ld = target_doc->hosp_list;
			    while (ld->next_doctor) ld = ld->next_doctor; // 使用 common.h 中的 next_doctor 指针
			    ld->next_doctor = n;
			}
            saveHospitalization(sys->hosp_head);
            saveWard(sys->ward_head);
            printf("\n[成功] 已按管理员规定办理入院！\n关联医生: %s, 关联医护: %s\n", target_doc->name, target_staff->name);
            system("pause");
        }

        // --- 3. 办理出院 (增加双重确认) ---
        else if (op == 2) {
            printf("请输入出院记录序号 (输入 0 返回): ");
            int tidx = putin_int_retry();
            if (tidx == 0) continue;

            Hospitalization* t = p->hosp_list;
            for (i = 1; i < tidx && t; i++) t = t->next_patient;

            if (t && t->status == 2) {
                printf("\a[确认] 办理患者 [%s] 出院？(床位: %s) [Y/N]: ", p->name, t->bed_no);
                char confirm[10];
                scanf("%s", confirm);
                if (strcmp(confirm, "Y") != 0 && strcmp(confirm, "y") != 0) {
                    printf("操作已取消。\n");
                }
                else {
                    t->status = 3; // 已出院
                    DateTime dt;
                    getCurrentTime(&dt);
                    sprintf(t->out_time, "%04d-%02d-%02d_%02d:%02d", dt.year, dt.month, dt.day, dt.hour, dt.min);

                    // 释放床位
                    Ward* w = sys->ward_head;
                    int found = 0;
                    while (w) {
                        if (w->ward_id == atoi(t->room_no)) {
                            Bed* b = w->bed_list;
                            while (b) {
                                if (strcmp(b->bed_no, t->bed_no) == 0) {
                                    b->status = 1;
                                    b->patient_id = 0;
                                    w->used_bed--;
                                    found = 1; break;
                                }
                                b = b->next_ward;
                            }
                        }
                        if (found) break;
                        w = w->next;
                    }
                    saveHospitalization(sys->hosp_head);
                    saveWard(sys->ward_head);
                    printf("\n[成功] 出院手续已办结，床位已释放。\n");
                }
            }
            else {
                printf("\n[错误] 未找到处于“在院”状态的有效记录。\n");
            }
            system("pause");
        }
        // --- 4. 删除住院记录 (支持逻辑校验与双链表解绑) ---
		else if (op == 3) {
	    printf("请输入要删除的记录序号 (输入 0 返回): ");
	    int tidx = putin_int_retry();
	    if (tidx <= 0) continue;
	
	    Hospitalization *prev_p = NULL, *curr_p = p->hosp_list;
	    // 定位患者链表中的目标节点
	    for (i = 1; i < tidx && curr_p; i++) {
	        prev_p = curr_p;
	        curr_p = curr_p->next_patient;
	    }
	
	    if (!curr_p) {
	        printf("[错误] 序号超出范围。\n");
	        system("pause"); continue;
	    }
	
	    // 安全校验：禁止直接删除“在院”状态的记录
	    // 因为在院记录关联着床位的占用状态和科室的 used_bed 计数
	    if (curr_p->status == 2) {
	        printf("[拒绝] 该记录状态为“在院”，请先办理出院再进行删除。\n");
	        system("pause"); continue;
	    }
	
	    printf("\a[危险] 确定要彻底删除该住院记录吗？(记录ID: %d) [Y/N]: ", curr_p->hosp_id);
	    char confirm[10];
	    scanf("%s", confirm);
	    if (strcmp(confirm, "Y") != 0 && strcmp(confirm, "y") != 0) {
	        printf("已取消操作。\n");
	    } 
	    else {
	        int target_id = curr_p->hosp_id;
	
	        // A. 从患者个人链表 (p->hosp_list) 中移除
	        if (!prev_p) {
	            p->hosp_list = curr_p->next_patient;
	        } else {
	            prev_p->next_patient = curr_p->next_patient;
	        }
	
	        // B. 从全局系统链表 (sys->hosp_head) 中移除
	        Hospitalization *prev_g = NULL, *curr_g = sys->hosp_head;
	        while (curr_g) {
	            if (curr_g->hosp_id == target_id) {
	                if (!prev_g) sys->hosp_head = curr_g->next_global;
	                else prev_g->next_global = curr_g->next_global;
	                break;
	            }
	            prev_g = curr_g;
	            curr_g = curr_g->next_global;
	        }
			// C. 【新增】从医生负责链表移除 (非常重要！)
	        Doctor* d = sys->doc_head;
	        while(d) {
	            if(d->id == curr_p->doctor_id) {
	                Hospitalization *prev_d = NULL, *curr_d = d->hosp_list;
	                while(curr_d) {
	                    if(curr_d->hosp_id == target_id) {
	                        if(!prev_d) d->hosp_list = curr_d->next_doctor;
	                        else prev_d->next_doctor = curr_d->next_doctor;
	                        break;
	                    }
	                    prev_d = curr_d;
	                    curr_d = curr_d->next_doctor;
	                }
	                break;
	            }
	            d = d->next;
	        }
	        
	        MedicalStaff* ms = sys->staff_head;
	        while(ms) {
	            if(ms->id == curr_p->staff_id) {
	                Hospitalization *prev_s = NULL, *curr_s = ms->hosp_list;
	                while(curr_s) {
	                    if(curr_s->hosp_id == target_id) {
	                        if(!prev_s) ms->hosp_list = curr_s->next_staff;
	                        else prev_s->next_staff = curr_s->next_staff;
	                        break;
	                    }
	                    prev_s = curr_s;
	                    curr_s = curr_s->next_staff;
	                }
	                break;
	            }
	            ms = ms->next;
	        }
		        // C. 释放内存并同步到文件
	        free(curr_p); 
	        saveHospitalization(sys->hosp_head);
	        printf("\n[成功] 记录已从系统永久移除。\n");
	    }
	    system("pause");
	}
    }
    
}

// 多维度查询患者（编号 / 姓名 / 科室）
void adminPatientSearchMulti(AppSystem* sys, Department* dept_head)
{
    if (!sys || !sys->pat_head) {
        system("cls");
        printf("=========================================\n");
        printf("       多维度查询患者\n");
        printf("=========================================\n");
        printf("        暂无患者数据！\n");
        printf("=========================================\n");
        system("pause");
        return;
    }

    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||                 多 维 度 查 询                  ||\n");
        printf("||=================================================||\n");
        printf("||               1. 按患者编号查询                 ||\n");
        printf("||               2. 按患者姓名查询                 ||\n");
        printf("||               3. 按就诊科室查询                 ||\n");
        printf("||               0. 返回上一级                     ||\n");
        printf("=====================================================\n");
        printf("请选择查询维度：");

        int op = putin_int_retry();

        if (op < 0 || op > 3) {
            printf("\n[错误] 输入无效！请输入 0-3 之间的选项。\n");
            system("pause");
            continue;
        }

        if (op == 0) break;

        int foundCount = 0;
        system("cls");
        printf("=====================================================================================================\n");
        printf("                                          查询结果列表\n");
        printf("=====================================================================================================\n");

        switch (op) {
        case 1: { // 【按ID查询】
            printf("请输入要查询的患者ID: ");
            int qid = putin_int_retry();
            Patients* p = sys->pat_head;
            while (p) {
                if (p->id == qid) {
                    printf("  ID:%-8d | 姓名:%-10s | 性别:%-6s | 电话:%s\n",
                        p->id, p->name, p->gender, p->phone);
                    foundCount++;
                    break; // ID唯一，找到即停
                }
                p = p->next;
            }
            break;
        }

        case 2: { // 【按姓名模糊查询】
            char qname[50];
            printf("请输入患者姓名关键字: ");
            scanf("%49s", qname);
            Patients* p = sys->pat_head;
            while (p) {
                if (strstr(p->name, qname) != NULL) {
                    printf("  ID:%-8d | 姓名:%-10s | 性别:%-6s | 身份证:%s\n",
                        p->id, p->name, p->gender, p->idCard);
                    foundCount++;
                }
                p = p->next;
            }
            break;
        }

        case 3: { // 【按科室关联查询】
            printf("请输入查询的科室ID: ");
            int qdid = putin_int_retry();

            // 1. 修正报错：检查科室是否存在（使用 dept_id 而非 id）
            Department* d = dept_head;
            while (d && d->dept_id != qdid) d = d->next;

            if (!d) {
                printf("\n[错误] 系统中不存在 ID 为 %d 的科室。\n", qdid);
            }
            else {
                printf("\n--- 正在检索 [%s] 的接诊患者 ---\n", d->dept_name);
                // 2. 跨表联动：通过挂号记录反查患者详情
                Registration* r = sys->reg_head;
                while (r) {
                    if (r->dept_id == qdid) {
                        Patients* p = sys->pat_head;
                        while (p && p->id != r->patient_id) p = p->next;

                        if (p) {
                            printf("  挂号日期:%-12s | 患者ID:%-8d | 姓名:%-10s | 医生:%s\n",
                                r->reg_time, p->id, p->name, r->doctor_name);
                            foundCount++;
                        }
                    }
                    r = r->next_global;
                }
            }
            break;
        }
        }

        if (foundCount == 0 && op != 0) {
            printf("\n  [信息] 未找到匹配的记录。\n");
        }
        else {
            printf("\n  [成功] 共检索到 %d 条匹配记录。\n", foundCount);
        }
        printf("=====================================================================================================\n");
        system("pause");
    }

}
// ====================== 1. 日期逻辑校验函数======================
int check_date_format(const char* date) {
    if (strlen(date) != 10) return 0;
    int i;
    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (date[i] != '-') return 0;
        }
        else {
            if (!isdigit(date[i])) return 0;
        }
    }
    int y = atoi(date), m = atoi(date + 5), d = atoi(date + 8);
    if (y < 1900 || y > 2100 || m < 1 || m > 12) return 0;
    int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) days_in_month[1] = 29;
    if (d < 1 || d > days_in_month[m - 1]) return 0;
    return 1;
}
// 按时间查询接诊患者（挂号记录）-> 日期范围查询
void adminPatientQueryByTime(AppSystem* sys)
{
    // 1. 数据源安全性检查
    if (!sys || !sys->reg_head) {
        system("cls");
        printf("=========================================\n");
        printf("      按日期范围查询挂号记录\n");
        printf("=========================================\n");
        printf("  [提示] 暂无挂号数据，无法查询！\n");
        printf("=========================================\n");
        system("pause");
        return;
    }

    while (1) {
        system("cls");
        printf("=========================================\n");
        printf("      按日期范围查询挂号记录\n");
        printf("=========================================\n");
        printf("  请输入查询日期 (格式: YYYY-MM-DD)\n");
        printf("  输入 '0' 结束并返回主菜单\n");
        printf("=========================================\n");

        char start_date[15];
        char end_date[15];

        // 步骤1：获取并校验开始日期
        while (1) {
            printf("  1. 请输入 开始日期: ");
            scanf("%14s", start_date);
            if (strcmp(start_date, "0") == 0) return; // 退出函数
            if (check_date_format(start_date)) break; // 格式正确，进入下一步
            printf("  [错误] 格式不规范(如2026-05-01)或日期无效，请重试！\n");
        }

        // 步骤2：获取并校验结束日期
        while (1) {
            printf("  2. 请输入 结束日期: ");
            scanf("%14s", end_date);
            if (strcmp(end_date, "0") == 0) return; // 退出函数

            if (!check_date_format(end_date)) {
                printf("  [错误] 格式不规范或日期无效，请重试！\n");
                continue;
            }

            // 逻辑检查：结束日期 >= 开始日期
            if (strcmp(end_date, start_date) < 0) {
                printf("  [错误] 结束日期不能早于开始日期(%s)，请重新输入！\n", start_date);
                continue;
            }
            break; // 格式与逻辑均正确，跳出输入循环
        }

        // 步骤3：执行查询并展示结果
        system("cls");
        int foundCount = 0;
        printf("===============================================================================================\n");
        printf("                          检索结果 (%s 至 %s)\n", start_date, end_date);
        printf("===============================================================================================\n");
        printf(" 挂号ID   患者ID   姓名      科室ID   挂号时间            费用     状态\n");
        printf("-----------------------------------------------------------------------------------------------\n");

        Registration* reg = sys->reg_head;
        while (reg) {
            char reg_d[11];
            strncpy(reg_d, reg->reg_time, 10);
            reg_d[10] = '\0';

            if (strcmp(reg_d, start_date) >= 0 && strcmp(reg_d, end_date) <= 0) {
                Patients* p = sys->pat_head;
                while (p && p->id != reg->patient_id) p = p->next;

                printf(" %-8d %-8d %-9s %-8d %-20s %.2f    %s\n",
                    reg->reg_id,
                    reg->patient_id,
                    p ? p->name : "已移除",
                    reg->dept_id,
                    reg->reg_time,
                    reg->reg_fee,
                    reg->status == 0 ? "已就诊" : reg->status == 2 ? "已过期" : "待诊");
                foundCount++;
            }
            reg = reg->next_global;
        }

        // 步骤4：查询完毕后的反馈
        if (foundCount == 0) {
            printf("\n  [信息] 该时间范围内未找到任何挂号记录。\n");
        }
        else {
            printf("\n  [成功] 共检索到 %d 条记录。\n", foundCount);
        }
        printf("===============================================================================================\n");

        system("pause");

    }
}

// ===================== 展示所有患者信息 =====================
void adminShowPatient(Patients* pat_head)
{
    // 无患者判断
    if (pat_head == NULL) {
        system("cls");
        printf("=========================================\n");
        printf("           所有患者信息\n");
        printf("=========================================\n");
        printf("        暂无任何患者数据！\n");
        printf("=========================================\n");
        system("pause");
        return;
    }

    system("cls");
    printf("=====================================================================================================\n");
    printf("                                          患者信息总表\n");
    printf("=====================================================================================================\n");
    printf("  患者ID    姓名      性别    年龄    电话               身份证号            密码\n");
    printf("-----------------------------------------------------------------------------------------------------\n");

    Patients* p = pat_head;
    while (p != NULL) {
        printf("  %-8d %-8s %-7s %-7d %-18s %-18s %-6s\n",
            p->id,           // 患者ID
            p->name,         // 姓名
            p->gender,       // 性别
            p->age,          // 年龄
            p->phone,        // 电话
            p->idCard,       // 身份证
            p->password);    // 6位密码

        p = p->next;
    }

    printf("=====================================================================================================\n");
    system("pause");
}



