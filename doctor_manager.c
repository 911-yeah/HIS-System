#include "doctor_manager.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tool.h"
#include "doctor.h"

// ===================== 医生管理子菜单（管理员专用） =====================
void adminDoctorManager(AppSystem *sys, Department *dept_head)
{
    if (!sys) return;

    int choice;
    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||                医生管理中心                     ||\n");
        printf("=====================================================\n");
        printf("||  1. 查看所有医生                                ||\n");
        printf("||-------------------------------------------------||\n");
        printf("||  2. 医生信息管理（增/删/改基础信息）            ||\n");
        printf("||  3. 修改医生所属科室                            ||\n");
        printf("||  4. 修改医生职称 & 挂号费                       ||\n");
        printf("||  5. 修改医生出诊星期（周天）                    ||\n");
        printf("||  6. 重置医生账号密码                            ||\n");
        printf("||  7. 管理医生请假                                ||\n");
        printf("||-------------------------------------------------||\n");
        printf("||  0. 返回上一级                                  ||\n");
        printf("=====================================================\n");
        printf(" 请选择：");
        choice = putin_int_retry();

        switch (choice) {
        case 1:
            adminShowDoctor(sys->doc_head);
            break;
        case 2:
            // 子菜单：增删改基础信息
            adminDoctorInfoCRUD(sys, dept_head);
            break;
        case 3:
            adminChangeDoctorDept(sys);
            break;
        case 4:
            adminChangeDoctorTitleAndFee(sys);
            break;
        case 5:
            adminChangeDoctorWorkWeek(sys);
            break;
        case 6:
            adminChangeDoctorAccount(sys);
            break;
        case 7:
            adminChangeDoctorStatus(sys);
            break;
        case 0:
            return;
        default:
            printf("|| 输入错误！                                   ||\n");
            printf("=====================================================\n");
            system("pause");
        }
    }
}

// ===================== 【新增】子菜单：增删改基础信息 =====================
void adminDoctorInfoCRUD(AppSystem *sys, Department *dept_head)
{
    int c;
    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||              医生信息管理                       ||\n");
        printf("=====================================================\n");
        printf("||  1. 新增医生                                    ||\n");
        printf("||  2. 删除医生                                    ||\n");
        printf("||  3. 修改基础信息（姓名/性别/电话/专长）        ||\n");
        printf("||  0. 返回                                        ||\n");
        printf("=====================================================\n");
        printf(" 请选择：");
        c = putin_int_retry();

        switch (c) {
        case 1: adminAddDoctor(sys, dept_head); break;
        case 2: adminDeleteDoctor(sys, dept_head); break;
        case 3: adminEditDoctorBasicInfo(sys); break;
        case 0: return;
        default:
            printf("输入错误！\n");
            system("pause");
        }
    }
}

// ===================== 1. 查看所有医生 =====================
void adminShowDoctor(Doctor *doc_head)
{
    if (!doc_head) {
        system("cls");
        printf("=====================================================\n");
        printf("||              暂无医生数据！                     ||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    system("cls");
    printf("===============================================================================================================\n");
    printf("||                                            所有医生信息                                                   ||\n");
    printf("===============================================================================================================\n");
    printf("||  医生ID   姓名     性别   职称  科室ID  账号        电话         专长        挂号费  最大接诊  状态       ||\n");
    printf("||-----------------------------------------------------------------------------------------------------------||\n");

    Doctor *d = doc_head;
    while (d) {
        printf("||  %-7d %-8s %-6s %-6d %-7d %-11s %-12s %-12s %-8d %-9d %-2d       ||\n",
            d->id, d->name, d->gender, d->title, d->dept_id,
            d->account, d->phone, d->major, d->fee, d->max_accept, d->state);
        d = d->next;
    }

    printf("===============================================================================================================\n");
    system("pause");
}

// ===================== 2. 新增医生 =====================
void adminAddDoctor(AppSystem *sys, Department *dept_head)
{
    system("cls");
    printf("=====================================================\n");
    printf("||                新增医生                         ||\n");
    printf("=====================================================\n");

    Doctor *d = (Doctor*)malloc(sizeof(Doctor));
    memset(d, 0, sizeof(Doctor));

    char temp[50];
    int i, valid;

    // ===================== ID 校验（不能重复） =====================
    while (1) {
        printf(" 输入医生ID：");
        d->id = putin_int_retry();

        // 检查ID是否重复
        Doctor *chk = sys->doc_head;
        int exist = 0;
        while (chk) {
            if (chk->id == d->id) { exist = 1; break; }
            chk = chk->next;
        }
        if (!exist) break;
        printf("|| 该ID已存在！||\n");
    }

    // ===================== 姓名 =====================
    while (1) {
        printf(" 输入姓名：");
        scanf("%49s", temp);
        if (strlen(temp) < 1) { printf("|| 姓名不能为空！||\n"); continue; }
        int all_num = 1;
        for (i=0; temp[i]; i++) { if (!(temp[i]>='0'&&temp[i]<='9')) { all_num=0; break; } }
        if (all_num) { printf("|| 姓名不能为纯数字！||\n"); continue; }
        strcpy(d->name, temp); break;
    }

    // ===================== 性别 =====================
    while (1) {
        printf(" 输入性别：");
        scanf("%9s", temp);
        if (!strcmp(temp,"男") || !strcmp(temp,"女")) { strcpy(d->gender,temp); break; }
        printf("|| 只能输入 男/女！||\n");
    }

    // ===================== 职称 1-5 =====================
    while (1) {
        printf(" 输入职称(1-5)：");
        d->title = putin_int_retry();
        if (d->title>=1 && d->title<=5) break;
        printf("|| 职称必须 1~5！||\n");
    }

    // ===================== 科室ID =====================
    printf(" 输入科室ID：");
    d->dept_id = putin_int_retry();

    // ===================== 账号（不能重复） =====================
    while (1) {
        printf(" 输入登录账号：");
        scanf("%29s", temp);
        if (strlen(temp)<1) { printf("|| 账号不能为空！||\n"); continue; }

        Doctor *chk = sys->doc_head;
        int exist = 0;
        while (chk) {
            if (!strcmp(chk->account, temp)) { exist=1; break; }
            chk = chk->next;
        }
        if (!exist) { strcpy(d->account,temp); break; }
        printf("|| 账号已被使用！||\n");
    }

    // ===================== 密码 =====================
    while (1) {
        printf(" 输入密码：");
        scanf("%29s", temp);
        if (strlen(temp)>=4) { strcpy(d->password,temp); break; }
        printf("|| 密码至少4位！||\n");
    }

    // ===================== 电话 11位数字 =====================
    while (1) {
        printf(" 输入电话：");
        scanf("%19s", temp);
        if (strlen(temp)!=11) { printf("|| 必须11位手机号！||\n"); continue; }
        valid = 1;
        for (i=0; i<11; i++) { if (!(temp[i]>='0'&&temp[i]<='9')) valid=0; }
        if (valid) { strcpy(d->phone,temp); break; }
        printf("|| 手机号只能是数字！||\n");
    }

    // ===================== 专长 =====================
    while (1) {
        printf(" 输入专长：");
        scanf("%19s", temp);
        if (strlen(temp)>=1) { strcpy(d->major,temp); break; }
        printf("|| 专长不能为空！||\n");
    }

    // ===================== 挂号费 >0 =====================
    while (1) {
        printf(" 输入挂号费：");
        d->fee = putin_int_retry();
        if (d->fee > 0) break;
        printf("|| 挂号费必须大于0！||\n");
    }

    // ===================== 最大接诊 >0 =====================
    while (1) {
        printf(" 输入最大接诊数：");
        d->max_accept = putin_int_retry();
        if (d->max_accept > 0) break;
        printf("|| 最大接诊数必须大于0！||\n");
    }

    // 统一默认状态
    d->state = 1;
    d->next = sys->doc_head;
    sys->doc_head = d;

    saveDoctor(sys->doc_head);

    printf("|| 新增医生成功！||\n");
    printf("=====================================================\n");
    system("pause");
}

// ===================== 3. 删除医生 =====================
void adminDeleteDoctor(AppSystem *sys, Department *dept_head)
{
    system("cls");
    printf("=====================================================\n");
    printf("                 删除医生信息\n");
    printf("=====================================================\n");

    // 先展示所有医生，方便选择
    printf("当前医生列表：\n");
    printf("-----------------------------------------------------\n");
    Doctor *p = sys->doc_head;
    if (p == NULL) {
        printf("暂无医生信息！\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // 打印所有医生 ID + 姓名
    while (p != NULL) {
        printf("ID：%-6d 姓名：%s\n", p->id, p->name);
        p = p->next;
    }
    printf("-----------------------------------------------------\n");

    // 输入要删除的医生ID，0返回
    int id;
    while (1) {
        printf("输入要删除的医生ID（0=返回）：");
        if (scanf("%d", &id) == 1) {
            while (getchar() != '\n'); // 清空缓冲区
            break;
        } else {
            while (getchar() != '\n');
            printf("输入错误，请输入数字！\n");
        }
    }

    // 0 直接返回
    if (id == 0) {
        printf("已取消操作！\n");
        system("pause");
        return;
    }

    // 查找医生
    Doctor *d = sys->doc_head;
    Doctor *pre = NULL;
    while (d && d->id != id) {
        pre = d;
        d = d->next;
    }

    if (!d) {
        printf("未找到该医生！\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // ===================== 规则1：今天值班 → 禁止删除 =====================
    DateTime now = sys->current_time;
    int today = getRealWeekday(now.year, now.month, now.day);
    char today_str[4];
    sprintf(today_str, "%d", today);
    if (strstr(d->work_time, today_str) != NULL) {
        printf("错误：该医生今日值班，无法删除！\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // ===================== 规则2：未来挂号 → 置为无效 =====================
    int has_future = 0;
    Registration *reg = sys->reg_head;
    while (reg) {
        if (reg->doctor_id == id && reg->status == 1) {
            int r_year, r_month, r_day;
            if (sscanf(reg->reg_time, "%d-%d-%d", &r_year, &r_month, &r_day) == 3) {
                if (r_year > now.year ||
                    (r_year == now.year && r_month > now.month) ||
                    (r_year == now.year && r_month == now.month && r_day > now.day))
                {
                    reg->status = 4;
                    has_future = 1;
                }
            }
        }
        reg = reg->next_global;
    }

    if (has_future) {
        printf("该医生存在未来预约，已全部置为无效(状态4)！\n");
        printf("医生已保留，未删除！\n");
        saveRegistration(sys->reg_head);
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // ===================== 执行删除 =====================
    if (pre == NULL)
        sys->doc_head = d->next;
    else
        pre->next = d->next;

    free(d);
    bindDoctorToDept(dept_head, sys->doc_head);
    saveDoctor(sys->doc_head);

    printf("删除成功！\n");
    printf("=====================================================\n");
    system("pause");
}
// ===================== 4. 修改【基础信息】 =====================
void adminEditDoctorBasicInfo(AppSystem *sys)
{
    system("cls");
    printf("=====================================================\n");
    printf("||           修改医生基础信息                     ||\n");
    printf("=====================================================\n");

    printf(" 输入医生ID：");
    int id = putin_int_retry();

    Doctor *d = sys->doc_head;
    while (d != NULL)
    {
        if (d->id == id)
        {
            char temp[50];
            int i, is_all_num;

            // ===================== 姓名校验 =====================
            while (1)
            {
                printf(" 输入新姓名：");
                scanf("%49s", temp);
                if (strlen(temp) < 1)
                {
                    printf("|| 姓名不能为空！||\n");
                    continue;
                }
                // 判断是否全数字
                is_all_num = 1;
                for (i = 0; temp[i] != '\0'; i++)
                {
                    if (!(temp[i] >= '0' && temp[i] <= '9'))
                    {
                        is_all_num = 0;
                        break;
                    }
                }
                if (is_all_num)
                {
                    printf("|| 姓名不能为纯数字！||\n");
                    continue;
                }
                strcpy(d->name, temp);
                break;
            }

            // ===================== 性别校验 =====================
            while (1)
            {
                printf(" 输入新性别：");
                scanf("%9s", temp);
                if (strcmp(temp, "男") == 0 || strcmp(temp, "女") == 0)
                {
                    strcpy(d->gender, temp);
                    break;
                }
                printf("|| 性别只能输入：男 或 女！||\n");
            }

            // ===================== 电话校验（11位数字） =====================
            while (1)
            {
                printf(" 输入新电话：");
                scanf("%19s", temp);
                if (strlen(temp) != 11)
                {
                    printf("|| 手机号必须是11位！||\n");
                    continue;
                }
                int valid_phone = 1;
                for (i = 0; i < 11; i++)
                {
                    if (!(temp[i] >= '0' && temp[i] <= '9'))
                    {
                        valid_phone = 0;
                        break;
                    }
                }
                if (!valid_phone)
                {
                    printf("|| 手机号只能是数字！||\n");
                    continue;
                }
                strcpy(d->phone, temp);
                break;
            }

            // ===================== 专长校验 =====================
            while (1)
            {
                printf(" 输入新专长：");
                scanf("%19s", temp);
                if (strlen(temp) >= 1)
                {
                    strcpy(d->major, temp);
                    break;
                }
                printf("|| 专长不能为空！||\n");
            }

            // 保存
            saveDoctor(sys->doc_head);

            printf("|| 修改成功！||\n");
            printf("=====================================================\n");
            system("pause");
            return;
        }
        d = d->next;
    }

    printf("|| 未找到医生！||\n");
    printf("=====================================================\n");
    system("pause");
}

// ===================== 5. 修改【职称 + 挂号费】 =====================
void adminChangeDoctorTitleAndFee(AppSystem *sys)
{
    system("cls");
    printf("=====================================================\n");
    printf("||       修改医生职称 & 挂号费                     ||\n");
    printf("=====================================================\n");

    printf(" 输入医生ID：");
    int id = putin_int_retry();

    Doctor *d = sys->doc_head;
    while (d != NULL)
    {
        if (d->id == id)
        {
            int new_title;
            int new_fee;

            // ===================== 职称：必须 1-5 =====================
            while (1)
            {
                printf(" 当前职称：%d\n", d->title);
                printf(" 输入新职称(1-5)：");
                new_title = putin_int_retry();

                if (new_title >= 1 && new_title <= 5)
                    break;

                printf("|| 错误！职称只能是 1~5！||\n");
            }

            // ===================== 挂号费：必须 > 0 =====================
            while (1)
            {
                printf(" 当前挂号费：%d\n", d->fee);
                printf(" 输入新挂号费(正整数)：");
                new_fee = putin_int_retry();

                if (new_fee > 0)
                    break;

                printf("|| 错误！挂号费必须大于 0！||\n");
            }

            // 保存
            d->title = new_title;
            d->fee = new_fee;
            saveDoctor(sys->doc_head);

            printf("|| 修改成功！||\n");
            printf("=====================================================\n");
            system("pause");
            return;
        }
        d = d->next;
    }

    printf("|| 未找到医生！||\n");
    printf("=====================================================\n");
    system("pause");
}

// ===================== 6. 修改【出诊星期】 =====================
void adminChangeDoctorWorkWeek(AppSystem *sys)
{
    system("cls");
    printf("=====================================================\n");
    printf("||           修改医生出诊星期                     ||\n");
    printf("=====================================================\n");
    printf("||  规则：1=周一  2=周二  3=周三  4=周四  5=周五   ||\n");
    printf("||       6=周六  7=周日                            ||\n");
    printf("||  格式：1,2,3,4,5  (可带逗号，仅 1-7 数字有效)   ||\n");
    printf("=====================================================\n");

    printf(" 输入医生ID：");
    int id = putin_int_retry();

    Doctor *d = sys->doc_head;
    while (d != NULL)
    {
        if (d->id == id)
        {
            char input[50];
            char clean[50] = {0};
            int valid;

            printf(" 当前出诊星期：%s\n", d->work_time);

            while (1)
            {
                valid = 1;
                printf(" 输入新出诊星期：");
                scanf("%49s", input);

                // 第一步：先校验，不允许字母、重复、非法字符
                int used[8] = {0},i;
                for ( i = 0; input[i] != '\0'; i++)
                {
                    if (input[i] == ',') continue;

                    if (input[i] < '1' || input[i] > '7')
                    {
                        valid = 0;
                        break;
                    }

                    int num = input[i] - '0';
                    if (used[num])
                    {
                        valid = 0; // 数字重复
                        break;
                    }
                    used[num] = 1;
                }

                if (!valid)
                {
                    printf("|| 格式错误！只能输入 1-7，用逗号分隔，不重复！||\n");
                    continue;
                }

                // 第二步：自动去掉逗号，只保留数字
                int idx = 0;
                for ( i = 0; input[i] != '\0'; i++)
                {
                    if (input[i] >= '1' && input[i] <= '7')
                    {
                        clean[idx++] = input[i];
                    }
                }
                clean[idx] = '\0';

                break;
            }

            // 保存纯数字
            strcpy(d->work_time, clean);
            saveDoctor(sys->doc_head);

            printf("|| 修改成功！||\n");
            printf("=====================================================\n");
            system("pause");
            return;
        }

        d = d->next;
    }

    printf("|| 未找到医生！||\n");
    printf("=====================================================\n");
    system("pause");
}

// ===================== 7. 修改科室 =====================
void adminChangeDoctorDept(AppSystem *sys)
{
    printf("=====================================================\n");
    printf(" 输入医生ID：");
    int id = putin_int_retry();

    printf(" 输入新科室ID：");
    int new_dept = putin_int_retry();

    // 1. 查找医生
    Doctor *d = sys->doc_head;
    while (d && d->id != id) {
        d = d->next;
    }

    if (!d) {
        printf("|| 未找到医生！||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // 2. 不能转到自己当前科室
    if (d->dept_id == new_dept) {
        printf("|| 医生已在该科室，无需修改！||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // 3. 检查新科室是否存在
    int dept_exist = 0;
    Department *dept = sys->dept_head;
    while (dept) {
        if (dept->dept_id == new_dept) {
            dept_exist = 1;
            break;
        }
        dept = dept->next;
    }
    if (!dept_exist) {
        printf("|| 错误：该科室不存在！||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // 4. 今天值班 → 禁止转科
    DateTime now = sys->current_time;
    int today = getRealWeekday(now.year, now.month, now.day);
    char today_str[4];
    sprintf(today_str, "%d", today);
    if (strstr(d->work_time, today_str) != NULL) {
        printf("|| 错误：医生今日值班，无法转科！||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // 5. 未来有有效挂号 → 禁止转科
    int has_future = 0;
    Registration *reg = sys->reg_head;
    while (reg) {
        if (reg->doctor_id == id && reg->status == 1) {
            int r_year, r_month, r_day;
            if (sscanf(reg->reg_time, "%d-%d-%d", &r_year, &r_month, &r_day) == 3) {
                if (r_year > now.year ||
                    (r_year == now.year && r_month > now.month) ||
                    (r_year == now.year && r_month == now.month && r_day > now.day))
                {
                    has_future = 1;
                    break;
                }
            }
        }
        reg = reg->next_global;
    }

    if (has_future) {
        printf("|| 错误：医生存在未来预约，无法转科！||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }

    // ===================== 全部安全 → 允许转科 =====================
    d->dept_id = new_dept;
    saveDoctor(sys->doc_head);

    printf("|| 科室修改成功！||\n");
    printf("=====================================================\n");
    system("pause");
}

// ===================== 8. 管理员：仅恢复医生默认密码 =====================
void adminChangeDoctorAccount(AppSystem *sys)
{
    printf("=====================================================\n");
    printf(" 输入医生ID：");
    int id = putin_int_retry();

    Doctor *d = sys->doc_head;
    while (d) {
        if (d->id == id) {
            // 管理员只能重置为默认密码，不能改账号
            char default_pwd[] = "123456";
            strcpy(d->password, default_pwd);
            saveDoctor(sys->doc_head);

            // ========== 重置完成，显示完整信息 ==========
            printf("|| 医生密码重置成功！||\n");
            printf("|| 医生姓名：%s ||\n", d->name);
            printf("|| 登录账号：%s ||\n", d->account);
            printf("|| 重置密码：123456 ||\n");
            printf("=====================================================\n");
            system("pause");
            return;
        }
        d = d->next;
    }

    printf("|| 未找到医生！||\n");
    printf("=====================================================\n");
    system("pause");
}

// ===================== 9. 请假管理 =====================
void adminChangeDoctorStatus(AppSystem *sys) {
    int c;
    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||              医生请假管理                       ||\n");
        printf("=====================================================\n");
        printf("||  1. 新增请假                                    ||\n");
        printf("||  2. 查看所有请假                                ||\n");
        printf("||  3. 删除请假                                    ||\n");
        printf("||  0. 返回                                        ||\n");
        printf("=====================================================\n");
        printf("|| 请选择：");
        c = putin_int_retry();

        switch (c) {
            case 1: adminAddLeave(sys); break;
            case 2: adminShowAllLeave(sys); break;
            case 3: adminDeleteLeave(sys); break;
            case 0: return;
            default: printf("输入错误！\n"); system("pause");
        }
    }
}

// ===================== 以下函数不变 =====================
static void saveLeaveList(AppSystem *sys) {
    FILE *fp = fopen("txt/doctor_leave.txt", "w");
    if (!fp) return;
    fprintf(fp, "leave_id doctor_id name start_date start_time end_date end_time reason\n");
    Leave *p = sys->leave_head;
    while (p) {
        fprintf(fp, "%d %d %s %s %s %s %s %s\n",
            p->leave_id, p->doctor_id, p->name,
            p->start_date, p->start_time, p->end_date, p->end_time, p->reason);
        p = p->next;
    }
    fclose(fp);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

// 你原来的结构体我就不重复定义了，直接用你的结构

// 判断是否为闰年
int isLeapYear(int year) {
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        return 1;
    return 0;
}

// 获取某月最大天数
int getMaxDay(int year, int month) {
    if (month < 1 || month > 12) return 0;

    int day[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && isLeapYear(year)) return 29;
    return day[month-1];
}

// 管理员新增医生请假（修复版：日期+时间合法性校验）
void adminAddLeave(AppSystem *sys) {
    system("cls");
    printf("=====================================================\n");
    printf("||              新增医生请假                       ||\n");
    printf("=====================================================\n");

    int doctor_id;
    Doctor *d = NULL;

    while (1) {
        printf("|| 输入医生ID（0=取消）：");
        if (scanf("%d", &doctor_id) != 1) {
            while (getchar() != '\n');
            printf("||  错误！请输入数字！                          ||\n");
            continue;
        }
        if (doctor_id == 0) {
            printf("||  已取消！                                       ||\n");
            system("pause");
            return;
        }
        d = sys->doc_head;
        while (d && d->id != doctor_id) d = d->next;
        if (d) break;
        printf("||  错误！未找到该医生！                          ||\n");
    }
    while (getchar() != '\n');

    Leave *node = (Leave*)malloc(sizeof(Leave));
    memset(node, 0, sizeof(Leave));
    node->doctor_id = d->id;
    strcpy(node->name, d->name);

    char date_buf[20], time_buf[20];
    int sy, sm, sd, sh, smi, ss; // ss 秒，不用存

    // ====================== 开始日期（合法校验） ======================
    while (1) {
        printf("|| 开始日期（格式：YYYY-MM-DD，0=取消）：");
        fgets(date_buf, sizeof(date_buf), stdin);
        date_buf[strcspn(date_buf, "\n")] = 0;
        if (strcmp(date_buf, "0") == 0) {
            free(node);
            printf("||  已取消！\n");
            system("pause");
            return;
        }
        if (sscanf(date_buf, "%d-%d-%d", &sy, &sm, &sd) == 3) {
            // 月份必须 1-12
            if (sm < 1 || sm > 12) {
                printf("||  错误！月份必须在 1~12 之间！\n");
                continue;
            }
            // 日期必须合法
            int maxd = getMaxDay(sy, sm);
            if (sd < 1 || sd > maxd) {
                printf("||  错误！日期超出当月范围！\n");
                continue;
            }
            break;
        }
        printf("||  错误！日期格式不正确！\n");
    }

    // ====================== 开始时间（合法校验） ======================
    while (1) {
        printf("|| 开始时间（格式：HH:MM:SS，0=取消）：");
        fgets(time_buf, sizeof(time_buf), stdin);
        time_buf[strcspn(time_buf, "\n")] = 0;
        if (strcmp(time_buf, "0") == 0) {
            free(node);
            printf("||  已取消！\n");
            system("pause");
            return;
        }
        if (sscanf(time_buf, "%d:%d:%d", &sh, &smi, &ss) == 3) {
            if (sh < 0 || sh > 23) { printf("||  错误！小时必须 0~23！\n"); continue; }
            if (smi < 0 || smi > 59) { printf("||  错误！分钟必须 0~59！\n"); continue; }
            break;
        }
        printf("||  错误！时间格式不正确！\n");
    }
    sprintf(node->start_date, "%04d-%02d-%02d", sy, sm, sd);
    sprintf(node->start_time, "%02d:%02d:00", sh, smi);

    // ====================== 结束日期（合法校验） ======================
    int ey, em, ed, eh, emi, es;
    while (1) {
        printf("|| 结束日期（格式：YYYY-MM-DD，0=取消）：");
        fgets(date_buf, sizeof(date_buf), stdin);
        date_buf[strcspn(date_buf, "\n")] = 0;
        if (strcmp(date_buf, "0") == 0) {
            free(node);
            printf("||  已取消！\n");
            system("pause");
            return;
        }
        if (sscanf(date_buf, "%d-%d-%d", &ey, &em, &ed) == 3) {
            if (em < 1 || em > 12) {
                printf("||  错误！月份必须在 1~12 之间！\n");
                continue;
            }
            int maxd = getMaxDay(ey, em);
            if (ed < 1 || ed > maxd) {
                printf("||  错误！日期超出当月范围！\n");
                continue;
            }
            break;
        }
        printf("||  错误！日期格式不正确！\n");
    }

    // ====================== 结束时间（合法校验） ======================
    while (1) {
        printf("|| 结束时间（格式：HH:MM:SS，0=取消）：");
        fgets(time_buf, sizeof(time_buf), stdin);
        time_buf[strcspn(time_buf, "\n")] = 0;
        if (strcmp(time_buf, "0") == 0) {
            free(node);
            printf("||  已取消！\n");
            system("pause");
            return;
        }
        if (sscanf(time_buf, "%d:%d:%d", &eh, &emi, &es) == 3) {
            if (eh < 0 || eh > 23) { printf("||  错误！小时必须 0~23！\n"); continue; }
            if (emi < 0 || emi > 59) { printf("||  错误！分钟必须 0~59！\n"); continue; }
            break;
        }
        printf("||  错误！时间格式不正确！\n");
    }
    sprintf(node->end_date, "%04d-%02d-%02d", ey, em, ed);
    sprintf(node->end_time, "%02d:%02d:00", eh, emi);

    // 时间先后判断
    int t1 = sy * 100000000 + sm * 1000000 + sd * 10000 + sh * 100 + smi;
    int t2 = ey * 100000000 + em * 1000000 + ed * 10000 + eh * 100 + emi;
    if (t2 < t1) {
        printf("||  错误！结束时间不能早于开始时间！\n");
        free(node);
        system("pause");
        return;
    }

    // 重复请假判断
    Leave *lp = sys->leave_head;
    while (lp) {
        if (lp->doctor_id == doctor_id) {
            int ly1, lm1, ld1, lh1, lmi1, lss1;
            int ly2, lm2, ld2, lh2, lmi2, lss2;
            if (sscanf(lp->start_date, "%d-%d-%d", &ly1, &lm1, &ld1) == 3 &&
                sscanf(lp->start_time, "%d:%d:%d", &lh1, &lmi1, &lss1) == 3 &&
                sscanf(lp->end_date, "%d-%d-%d", &ly2, &lm2, &ld2) == 3 &&
                sscanf(lp->end_time, "%d:%d:%d", &lh2, &lmi2, &lss2) == 3)
            {
                int lt1 = ly1 * 100000000 + lm1 * 1000000 + ld1 * 10000 + lh1 * 100 + lmi1;
                int lt2 = ly2 * 100000000 + lm2 * 1000000 + ld2 * 10000 + lh2 * 100 + lmi2;
                if (!(t2 < lt1 || t1 > lt2)) {
                    printf("||  错误！该医生此时间段已请假！\n");
                    free(node);
                    system("pause");
                    return;
                }
            }
        }
        lp = lp->next;
    }

    // 请假原因
    char reason_buf[100];
    while (1) {
        printf("|| 请假原因（0=取消）：");
        fgets(reason_buf, sizeof(reason_buf), stdin);
        reason_buf[strcspn(reason_buf, "\n")] = 0;
        if (strcmp(reason_buf, "0") == 0) {
            free(node);
            printf("||  已取消！\n");
            system("pause");
            return;
        }
        if (strlen(reason_buf) > 0) {
            strcpy(node->reason, reason_buf);
            break;
        }
        printf("||  错误！原因不能为空！\n");
    }

    // 生成请假ID
    int max_id = 0;
    Leave *p = sys->leave_head;
    while (p) {
        if (p->leave_id > max_id) max_id = p->leave_id;
        p = p->next;
    }
    node->leave_id = max_id + 1;

    // 插入链表
    node->next = sys->leave_head;
    sys->leave_head = node;

    saveLeaveList(sys);
    bindLeaveToDoctor(sys->doc_head, sys->leave_head);

    printf("||  新增请假成功！\n");
    system("pause");
    initDoctorTodayState(sys);
}
void adminShowAllLeave(AppSystem *sys) {
    system("cls");
    printf("=====================================================================================================\n");
    printf("||                                      所有医生请假记录                                           ||\n");
    printf("=====================================================================================================\n");
    printf("|| 请假ID | 医生ID| 姓名    | 开始日期   | 开始时间 | 结束日期   | 结束时间 | 原因                 ||\n");
    printf("||-------------------------------------------------------------------------------------------------||\n");

    Leave *p = sys->leave_head;
    int cnt = 0;
    while (p) {
        cnt++;
        printf("||  %-6d| %-6d| %-8s| %-11s| %-9s| %-11s| %-9s| %-20s ||\n",
            p->leave_id, p->doctor_id, p->name,
            p->start_date, p->start_time, p->end_date, p->end_time, p->reason);
        p = p->next;
    }
    if (cnt == 0) {
        printf("||                              暂无请假记录                                                     ||\n");
    }
    printf("=======================================================================================================\n");
    system("pause");
}

void adminDeleteLeave(AppSystem *sys) {
    system("cls");
    printf("=====================================================\n");
    printf("||                  删除医生请假                   ||\n");
    printf("=====================================================\n");

    // 安全输入：带校验
    int lid;
    while (1) {
        printf("输入要删除的请假ID（0=取消）：");
        if (scanf("%d", &lid) == 1) {
            while (getchar() != '\n');
            if (lid < 0) {
                printf("错误！ID不能为负数！\n");
                continue;
            }
            break;
        } else {
            while (getchar() != '\n');
            printf("错误！请输入有效数字！\n");
        }
    }

    if (lid == 0) {
        printf("已取消操作！\n");
        system("pause");
        return;
    }

    // 查找全局请假链表
    Leave *pre = NULL, *cur = sys->leave_head;
    while (cur && cur->leave_id != lid) {
        pre = cur;
        cur = cur->next;
    }

    if (!cur) {
        printf("未找到该请假记录！\n");
        system("pause");
        return;
    }

    // 从医生个人请假链表删除
    int doctor_id = cur->doctor_id;
    Doctor *doc = sys->doc_head;

    while (doc && doc->id != doctor_id) {
        doc = doc->next;
    }

    if (doc) {
        Leave *d_pre = NULL;
        Leave *d_cur = doc->leave_list;

        while (d_cur && d_cur->leave_id != lid) {
            d_pre = d_cur;
            d_cur = d_cur->next_doctor;
        }

        if (d_cur) {
            if (!d_pre)
                doc->leave_list = d_cur->next_doctor;
            else
                d_pre->next_doctor = d_cur->next_doctor;
        }
    }

    // 删除全局链表
    if (!pre)
        sys->leave_head = cur->next;
    else
        pre->next = cur->next;

    free(cur);
    saveLeaveList(sys);

    printf("删除成功！\n");
    system("pause");
    initDoctorTodayState(sys);
}
void saveDoctor(Doctor *doc_head)
{
    FILE *fp = fopen("txt/doctors.txt", "w");
    if (fp == NULL) {
        printf("医生信息保存失败！\n");
        return;
    }

    fprintf(fp, "工号 姓名 性别 职称 科室 账号 密码 电话 专长 出诊时间 挂号费 日上限 状态\n");

    Doctor *p = doc_head;
    while (p != NULL) {
        fprintf(fp, "%d %s %s %d %d %s %s %s %s %s %d %d %d\n",
            p->id, p->name, p->gender, p->title, p->dept_id,
            p->account, p->password, p->phone, p->major, p->work_time,
            p->fee, p->max_accept, p->state);
        p = p->next;
    }
    fclose(fp);
}
