#include "common.h"
#include "medicalstaff.h"
#include "tool.h"
#include "room.h"
#include "file.h"
#include "drug.h"
#include <time.h>

// ===================== 读取医务人员（纯读取，格式不改）=====================
MedicalStaff* readMedicalStaff() {
    FILE* fp = fopen("txt/medicalstaff.txt", "r");
    if (!fp) {
        printf("  【医务人员】数据加载失败\n");
        return NULL;
    }

    MedicalStaff *head = NULL, *tail = NULL;
    char buf[1024];
    fgets(buf, sizeof(buf), fp); // 跳过标题

    while (fgets(buf, sizeof(buf), fp)) {
        MedicalStaff* node = (MedicalStaff*)malloc(sizeof(MedicalStaff));
        if (!node) {
            printf("  【医务人员】节点创建失败\n");
            continue;
        }

        int ret = sscanf(buf, "%d %s %s %s %s %s %d",
            &node->id,
            node->name,
            node->gender,
            node->phone,
            node->account,
            node->password,
            &node->dept_id
        );

        if (ret != 7) {
            free(node);
            continue;
        }

        node->exam_list = NULL;
        node->hosp_list = NULL;
        node->order_list = NULL;
        node->item_list = NULL;
        node->next = NULL;

        if (!head) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    fclose(fp);
    printf("  【医务人员】数据加载完成\n");
    return head;
}

// ===================== 医务人员登录 =====================
MedicalStaff* staffLogin(MedicalStaff* staff_head) {
    if (!staff_head) {
        system("cls");
        printf("=====================================================\n");
        printf("||              暂无医务人员数据！                 ||\n");
        printf("=====================================================\n");
        system("pause");
        return NULL;
    }

    system("cls");
    printf("=====================================================\n");
    printf("||              医务人员登录                       ||\n");
    printf("=====================================================\n");

    char input_acc[30], input_pwd[30];
    printf(" 账号：");
    scanf("%29s", input_acc);
    printf(" 密码：");
    scanf("%29s", input_pwd);

    MedicalStaff* p = staff_head;
    while (p) {
        if (strcmp(p->account, input_acc) == 0 && strcmp(p->password, input_pwd) == 0) {
            printf("|| 登录成功！欢迎 %s ||\n", p->name);
            system("pause");
            return p;
        }
        p = p->next;
    }

    printf("|| 账号或密码错误 ||\n");
    system("pause");
    return NULL;
}

// ===================== 医务人员菜单 =====================
void staffMenu(MedicalStaff* self, AppSystem *sys) {
    if (!self) return;

    int choice;
    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("||              医务人员工作区                     ||\n");
        printf("|| 姓名：%-16s  科室ID：%-6d          ||\n", self->name, self->dept_id);
        printf("=====================================================\n");
        printf("||  1. 查看个人信息    2. 检查管理                 ||\n");
        printf("||  3. 住院管理        4. 药房发药                 ||\n");
        printf("||  0. 退出登录                                    ||\n");
        printf("=====================================================\n");
        printf(" 请选择：");
        choice = putin_int_retry();

        switch (choice) {
            case 1:
                system("cls");
                printf("=====================================================\n");
                printf("||                  个人信息                       ||\n");
                printf("=====================================================\n");
                printf(" 工号：%d\n", self->id);
                printf(" 姓名：%s\n", self->name);
                printf(" 性别：%s\n", self->gender);
                printf(" 电话：%s\n", self->phone);
                printf(" 账号：%s\n", self->account);
                printf(" 科室ID：%d\n", self->dept_id);
                system("pause");
                break;

            case 2:
            {
                int c;
                system("cls");
                printf("=====================================================\n");
                printf("||                   检查管理                       ||\n");
                printf("=====================================================\n");
                printf("|| 1. 检查结果录入（展示待检查） 2. 我的检查   0. 返回 ||\n");
                printf(" 请选择：");
                c = putin_int_retry();
                while (c < 0 || c > 2) {
                    printf(" 输入错误！请输入 0-2：");
                    c = putin_int_retry();
                }
                if (c == 0) break;
                if (c == 1) staffCheckResultWithList(sys, self);
                if (c == 2) staffShowMyExamination(self);
                break;
            }

            case 3:
            {
                int c;
                system("cls");
                printf("=====================================================\n");
                printf("||                   住院管理                       ||\n");
                printf("=====================================================\n");
                printf("|| 1.办理住院 2.办理出院 3.我的患者 4.床位清洁 0.返回 ||\n");
                printf(" 请选择：");
                c = putin_int_retry();
                while (c < 0 || c > 4) {
                    printf(" 输入错误！请输入 0-4：");
                    c = putin_int_retry();
                }
                if (c == 0) break;
                if (c == 1) nurseHandleAdmit(self, sys);
                if (c == 2) nurseHandleDischarge(self, sys);
                if (c == 3) nurseShowMyPatients(self, sys);
                if (c == 4) nurseCleanBed(sys);
                break;
            }

            case 4:
            {
                int c;
                system("cls");
                printf("=====================================================\n");
                printf("||                   药房发药                       ||\n");
                printf("=====================================================\n");
                printf("|| 1. 待发药单   2. 我的发药   3. 确认发药   0. 返回 ||\n");
                printf(" 请选择：");
                c = putin_int_retry();
                while (c < 0 || c > 3) {
                    printf(" 输入错误！请输入 0-3：");
                    c = putin_int_retry();
                }
                if (c == 0) break;
                if (c == 1) staffShowAllWaitDrugOrder(sys);
                if (c == 2) staffShowMyDrugItem(self,sys);
                if (c == 3) staffTakeDrug(sys, self);
                break;
            }

            case 0:
                printf("|| 已退出登录 ||\n");
                system("pause");
                return;

            default:
                printf("|| 输入错误 ||\n");
                system("pause");
                break;
        }
    }
}

// ===================== 床位清洁 =====================
void nurseCleanBed(AppSystem *sys) {
    system("cls");
    printf("=====================================================\n");
    printf("||                   床位清洁                       ||\n");
    printf("=====================================================\n");

    Bed *b = sys->bed_head;
    int cnt = 0;
    while (b) {
        if (b->status == 3) {
            printf(" 床位ID：%d  病房ID：%d  状态=待清洁\n", b->bed_id, b->ward_id);
            cnt++;
        }
        b = b->next;
    }

    if (cnt == 0) {
        printf("|| 暂无待清洁床位 ||\n");
        system("pause");
        return;
    }

    int id;
    printf(" 输入要清洁的床位ID：");
    id = putin_int_retry();

    b = sys->bed_head;
    while (b) {
        if (b->bed_id == id && b->status == 3) {
            b->status = 1;
            printf("|| 清洁完成，已设为可使用 ||\n");
            saveBed(sys->bed_head);
            system("pause");
            return;
        }
        b = b->next;
    }
    printf("|| 床位无效 ||\n");
    system("pause");
}

// ===================== 办理住院 =====================
void nurseHandleAdmit(MedicalStaff *self, AppSystem *sys) {
    system("cls");
    printf("=====================================================\n");
    printf("||                   办理住院                       ||\n");
    printf("=====================================================\n");

    Hospitalization *h = sys->hosp_head;
    int cnt = 0;
    while (h) {
        if (h->status == 1) {
            printf(" 住院ID：%d  患者ID：%d  待办理\n", h->hosp_id, h->patient_id);
            cnt++;
        }
        h = h->next_global;
    }

    if (cnt == 0) {
        printf("|| 无待办理住院 ||\n");
        system("pause");
        return;
    }

    int hid;
    printf(" 输入住院ID：");
    hid = putin_int_retry();

    h = sys->hosp_head;
    while (h) {
        if (h->hosp_id == hid && h->status == 1) break;
        h = h->next_global;
    }

    if (!h) {
        printf("|| 记录不存在 ||\n");
        system("pause");
        return;
    }

    // 选病房
    int wid;
    printf(" 输入分配病房ID：");
    wid = putin_int_retry();

    Ward *w = sys->ward_head;
    while (w && w->ward_id != wid) w = w->next;
    if (!w) {
        printf("|| 病房不存在 ||\n");
        system("pause");
        return;
    }

    // 选空闲床位
    Bed *b = sys->bed_head;
    int ok = 0;
    while (b) {
        if (b->ward_id == wid && b->status == 1) {
            printf(" 可用床位ID：%d  %s\n", b->bed_id, b->bed_no);
            ok = 1;
        }
        b = b->next;
    }

    if (!ok) {
        printf("|| 无空闲床位 ||\n");
        system("pause");
        return;
    }

    int bid;
    printf(" 输入床位ID：");
    bid = putin_int_retry();

    b = sys->bed_head;
    while (b) {
        if (b->bed_id == bid && b->ward_id == wid && b->status == 1) break;
        b = b->next;
    }

    if (!b) {
        printf("|| 床位不可用 ||\n");
        system("pause");
        return;
    }

    // 最终分配
    h->staff_id = self->id;
    h->status = 2;
    strcpy(h->bed_no, b->bed_no);
    strcpy(h->room_no, w->ward_name);

    DateTime dt;
    getCurrentTime(&dt);
    sprintf(h->in_time, "%04d-%02d-%02d %02d:%02d", dt.year, dt.month, dt.day, dt.hour, dt.min);

    b->status = 2;
    b->patient_id = h->patient_id;
    w->used_bed++;

    saveHospitalization(sys->hosp_head);
    saveWard(sys->ward_head);
    saveBed(sys->bed_head);

    printf("|| 住院办理成功！ ||\n");
    system("pause");
}

// ===================== 我的住院患者 =====================
void nurseShowMyPatients(MedicalStaff *self, AppSystem *sys) {
    system("cls");
    printf("=====================================================\n");
    printf("||                 我的住院患者                     ||\n");
    printf("=====================================================\n");

    Hospitalization *h = sys->hosp_head;
    int f = 0;
    while (h) {
        if (h->staff_id == self->id && h->status == 2) {
            printf(" 住院ID：%d  患者ID：%d  床位：%s\n", h->hosp_id, h->patient_id, h->bed_no);
            f = 1;
        }
        h = h->next_global;
    }

    if (!f) printf("|| 暂无患者 ||\n");
    system("pause");
}

// ===================== 办理出院 =====================
void nurseHandleDischarge(MedicalStaff *self, AppSystem *sys) {
    system("cls");
    printf("=====================================================\n");
    printf("||                   办理出院                       ||\n");
    printf("=====================================================\n");

    Hospitalization *h = sys->hosp_head;
    int cnt = 0;
    while (h) {
        if (h->status == 2) {
            printf(" 住院ID：%d  患者ID：%d  床位：%s\n", h->hosp_id, h->patient_id, h->bed_no);
            cnt++;
        }
        h = h->next_global;
    }

    if (cnt == 0) {
        printf("|| 无住院中患者 ||\n");
        system("pause");
        return;
    }

    int hid;
    printf(" 输入出院住院ID：");
    hid = putin_int_retry();

    h = sys->hosp_head;
    while (h) {
        if (h->hosp_id == hid && h->status == 2) break;
        h = h->next_global;
    }

    if (!h) {
        printf("|| 记录无效 ||\n");
        system("pause");
        return;
    }

    DateTime dt;
    getCurrentTime(&dt);
    sprintf(h->out_time, "%04d-%02d-%02d %02d:%02d", dt.year, dt.month, dt.day, dt.hour, dt.min);

    // 床位释放
    Bed *b = sys->bed_head;
    while (b) {
        if (strcmp(b->bed_no, h->bed_no) == 0) {
            b->status = 3; // 改为待清洁
            b->patient_id = 0;
            break;
        }
        b = b->next;
    }

    Ward *w = sys->ward_head;
    while (w && strcmp(w->ward_name, h->room_no) != 0) w = w->next;
    if (w) w->used_bed--;

    h->status = 3;
    saveHospitalization(sys->hosp_head);
    saveWard(sys->ward_head);
    saveBed(sys->bed_head);

    printf("|| 出院成功！床位已改为待清洁 ||\n");
    system("pause");
}

// ===================== 我的检查（修复格式） =====================
void staffShowMyExamination(MedicalStaff *self) {
    system("cls");
    printf("=====================================================\n");
    printf("||                   我的检查                      ||\n");
    printf("=====================================================\n");

    Examination *e = self->exam_list;
    int cnt = 0;
    while (e) {
        // 用固定宽度格式化，确保对齐不乱
        printf("|| 检查ID：%-3d\t患者ID：%-3d\t类型：%-10s\t||\n",
               e->exam_id, e->patient_id, e->exam_type);
        e = e->next_staff;
        cnt++;
    }
    if (cnt == 0)
        printf("||                      无检查                      ||\n");

    system("pause");
}
// ===================== 【合并函数】展示待检查 + 录入结果 =====================
void staffCheckResultWithList(AppSystem *sys, MedicalStaff *self) {
    system("cls");
    printf("=====================================================\n");
    printf("||               检查结果录入（待检查列表）        ||\n");
    printf("=====================================================\n");

    // 先展示所有待检查
    Examination *e = sys->exam_head;
    int cnt = 0;
    printf("==================== 待检查列表 =====================\n");
    while (e) {
        if (e->status == 0) {
            printf("|| 检查ID：%d\t患者ID：%d\t类型：%-5s       ||\n",
                   e->exam_id, e->patient_id, e->exam_type);
            cnt++;
        }
        e = e->next_global;
    }
    if (cnt == 0) {
        printf("||                     无待检查                     ||\n");
        printf("=====================================================\n");
        system("pause");
        return;
    }
    printf("=====================================================\n");

    // 直接录入检查ID
    printf(" 请输入要录入结果的检查ID：");
    int id = putin_int_retry();

    e = sys->exam_head;
    while (e) {
        if (e->exam_id == id) break;
        e = e->next_global;
    }

    if (!e || e->status != 0) {
        printf("||           检查记录无效或已完成/过期！             ||\n");
        system("pause");
        return;
    }

    // ===================== 彻底去掉 fgets，只用简单 scanf =====================
    char res[300];
    printf(" 请输入检查结果：");
    scanf("%s", res); // 干净无坑

    // 保存结果 + 检查时间
    strcpy(e->exam_result, res);
    e->status = 1;
    e->staff_id = self->id;

    DateTime now;
    getCurrentTime(&now);
    char time_str[30];
    sprintf(time_str, "%04d-%02d-%02d_%02d:%02d:%02d", now.year, now.month, now.day, now.hour, now.min);
    strcpy(e->exam_time, time_str);

    bindExamination(sys);
    saveExamination(sys->exam_head);

    printf("||                 检查结果录入成功！               ||\n");
    system("pause");
}

// ===================== 我的发药记录 =====================
void staffShowMyDrugItem(MedicalStaff *self, AppSystem *sys) {
    system("cls");
    printf("===============================================================================\n");
    printf("||                        我的发药记录汇总                                  ||\n");
    printf("===============================================================================\n");
    printf("   %-10s | %-12s | %-18s | %-8s | %-10s\n", 
           "发药时间", "药单ID", "药品名称", "数量", "状态");
    printf("-------------------------------------------------------------------------------\n");

    DrugItem *item = self->item_list;
    int cnt = 0;
    
    while (item) {
        Medicine *med = sys->med_head;
        while (med && med->med_id != item->med_id) {
            med = med->next;
        }
        char *med_name = med ? med->common_name : "已下架药品";

        printf("   %-10s | %-12d | %-18.15s | %-8d | %-10s\n",
               item->take_time, 
               item->do_id, 
               med_name, 
               item->quantity, 
               item->status == 1 ? "已发药" : "异常");

        item = item->next_stuff;
        cnt++;
    }

    if (cnt == 0) {
        printf("||                     暂无您的发药经办记录。                     ||\n");
    } else {
        printf("-------------------------------------------------------------------------------\n");
        printf("|| 合计：共经办 %d 项药品发放。 ||\n", cnt);
    }
    
    printf("===============================================================================\n");
    system("pause");
}

// ===================== 查看待发药单（含明细展示） =====================
void staffShowAllWaitDrugOrder(AppSystem *sys) {
    system("cls");
    printf("===========================================================================\n");
    printf("||                       待发药单详细列表                               ||\n");
    printf("===========================================================================\n");

    // 进入先自动检查过期
    autoMarkExpiredDrugOrder(sys);

    DrugOrder *order = sys->order_head;
    int order_cnt = 0;

    while (order) {
        if (order->status == 0 || order->status == 2) {
            order_cnt++;

            Patients *pat = sys->pat_head;
            while (pat && pat->id != order->patient_id) pat = pat->next;
            char *p_name = pat ? pat->name : "未知患者";

            char *status_str = "待发药";
            if (order->status == 2) status_str = "已过期";

            printf("\n 药单号: %-8d | 患者: %-10s | 时间: %s | 状态: %s\n",
                   order->do_id, p_name, order->create_time, status_str);
            printf(" -----------------------------------------------------------------------\n");
            printf("    %-10s | %-18s | %-12s | %-8s\n", "药品ID", "通用名称", "规格", "数量");

            DrugItem *item = order->item_list;
            if (!item) {
                printf("    (无药品明细)\n");
            } else {
                while (item) {
                    Medicine *med = sys->med_head;
                    while (med && med->med_id != item->med_id) med = med->next;

                    if (med) {
                        printf("    %-10d | %-18.15s | %-12.10s | x %-6d\n",
                               item->med_id, med->common_name, med->spec, item->quantity);
                    } else {
                        printf("    %-10d | %-18s | %-12s | x %-6d\n",
                               item->med_id, "已下架药品", "未知", item->quantity);
                    }
                    item = item->next_order;
                }
            }
            printf(" -----------------------------------------------------------------------\n");
        }
        order = order->next_global;
    }

    if (order_cnt == 0) {
        printf("\n||            目前没有待处理的药单。||\n");
    } else {
        printf("\n|| 共找到 %d 张药单（过期单无法发药）||\n", order_cnt);
    }

    printf("===========================================================================\n");
    system("pause");
}

// ===================== 发药（增加明细展示与打印凭证） =====================
void staffTakeDrug(AppSystem *sys, MedicalStaff *self) {
    system("cls");
    printf("\n=================================================================\n");
    printf("|| %-61s ||\n", "                  药 房 发 药 系 统");
    printf("||=============================================================||\n");

    // 先自动检查过期药单
    autoMarkExpiredDrugOrder(sys);

    int do_id;
    printf("|| 请输入要处理的药单ID (输入0返回): ");
    do_id = putin_int_retry();
    while (do_id < 0) {
        printf("|| 输入无效！药单ID不能为负数，请重新输入(0返回)：");
        do_id = putin_int_retry();
    }
    if (do_id == 0) return;

    // 查找药单
    DrugOrder *order = sys->order_head;
    while (order && order->do_id != do_id) order = order->next_global;

    if (!order) {
        printf("||-------------------------------------------------------------||\n");
        printf("|| 错误：未找到药单ID [%-10d]                         ||\n", do_id);
        printf("||=============================================================||\n");
        system("pause");
        return;
    }

    // ===================== 关键判断 =====================
    if (order->status == 2) {
        printf("|| 错误：该药单已超过24小时，已过期！无法发药                   ||\n");
        printf("||=============================================================||\n");
        system("pause");
        return;
    }
    if (order->status != 0) {
        printf("|| 提示：该药单已完成，无法重复发药！                           ||\n");
        printf("||=============================================================||\n");
        system("pause");
        return;
    }

    // 查找患者信息
    Patients *pat = sys->pat_head;
    while (pat && pat->id != order->patient_id) pat = pat->next;

    // 打印药单预览
    printf("||-------------------------------------------------------------||\n");
    printf("|| %-59s ||\n", "               待 发 药 明 细 核 对");
    printf("||-------------------------------------------------------------||\n");
    printf("|| %-8s | %-16s | %-10s | %-4s | %-6s ||\n", "ID", "药品名称", "规格", "数量", "库存");
    printf("||----------|------------------|------------|------|-----------||\n");

    DrugItem *item = order->item_list;
    int stock_ok = 1;
    while (item) {
        Medicine *m = sys->med_head;
        while (m && m->med_id != item->med_id) m = m->next;

        if (!m) {
            printf("|| %-8d | %-16s | %-10s | %-4d | %-7s ||\n", 
                   item->med_id, "已下架", "--", item->quantity, "×");
            stock_ok = 0;
        } else {
            printf("|| %-8d | %-16.14s | %-10.8s | %-4d | %-7d ||\n",
                   m->med_id, m->common_name, m->spec, item->quantity, m->stock);
            if (m->stock < item->quantity) stock_ok = 0;
        }
        
        item = item->next_order;
    }
    printf("||-------------------------------------------------------------||\n");

    if (!stock_ok) {
        printf("|| 错误：存在药品库存不足或已下架，无法发药！                   ||\n");
        printf("||=============================================================||\n");
        system("pause");
        return;
    }

    // 确认
    printf("|| 确认执行发药并扣除库存？(Y/N)：");
    char confirm[10];
    scanf("%9s", confirm);
    
    if (confirm[0] != 'Y' && confirm[0] != 'y'&&confirm[0] != 'N' && confirm[0] != 'n'){
		printf("||%-49s||\n", "  输入错误！");
		printf("=====================================================\n");
	    system("pause");
		return; 
	}
    if (confirm[0] != 'Y' && confirm[0] != 'y') {
        printf("|| 操作已取消。                                               ||\n");
        printf("||=============================================================||\n");
        system("pause");
        return;
    }

    // 执行扣库存逻辑 (保持原逻辑不变)
        item = order->item_list;
	    while (item) {
	        Medicine *m = sys->med_head;
	        while (m && m->med_id != item->med_id) m = m->next;
	        m->stock -= item->quantity;
	        m->status = (m->stock < m->threshold) ? 1 : 0;
	        
	        // ===== 生成出库记录 =====
	        StockLog *new_log = (StockLog *)malloc(sizeof(StockLog));  // 改名：new_log
	        if (new_log) {
	            DateTime now;
	            getCurrentTime(&now);
	            sprintf(new_log->time, "%04d-%02d-%02d %02d:%02d", 
	                    now.year, now.month, now.day, now.hour, now.min);
	            new_log->med_id = m->med_id;
	            strcpy(new_log->type, "出库");
	            strcpy(new_log->business, "发药出库");
	            new_log->quantity = item->quantity;
	            new_log->price = m->sell_price;
	            new_log->money = item->quantity * m->sell_price;
	            new_log->oper_id = self->id;
	            
	            // 生成批号（用临时指针遍历，不动 new_log）
	            int maxNum = 0;
	            StockLog *curr = sys->stock_log_head;  // ← 改名：curr
	            
	            while (curr) {
	                if (curr->batch[0] == 'B') {
	                    int num = atoi(curr->batch + 1);
	                    if (num > maxNum) maxNum = num;
	                }
	                curr = curr->next;
	            }
	            
	            // 用 new_log 设置批号并插入链表
	            sprintf(new_log->batch, "B%03d", maxNum + 1);
	            new_log->next = sys->stock_log_head;
	            sys->stock_log_head = new_log;
	        }
	        // ===== 出库记录结束 =====
	        
	        item->staff_id = self->id;
	        item->status = 1;
	        
	        DateTime now;
	        getCurrentTime(&now);
	        sprintf(item->take_time, "%04d-%02d-%02d %02d:%02d", 
	                now.year, now.month, now.day, now.hour, now.min);
	        item = item->next_order;
	    }
	    
	order->status = 1;
	order->staff_id = self->id;
	saveAllDrugData(sys);
	bindDrug(sys);

    // 最终凭证输出
    printf("\n|| 发药成功！正在生成发药凭证...                               ||\n");
    printf("||=============================================================||\n");
    printf("|| %-59s ||\n", "               发 药 凭 证 (已 完 成)");
    printf("||=============================================================||\n");
    printf("|| 药单编号: %-18d 患者姓名: %-18s ||\n", order->do_id, pat ? pat->name : "未知");
    printf("|| 经办人员: %-18s 发药时间: %-18s ||\n", self->name, order->create_time);
    printf("||=============================================================||\n");

    system("pause");
}

void autoMarkExpiredExamination(AppSystem *sys) {
    if (!sys) return;

    Examination *e = sys->exam_head;
    DateTime now;
    getCurrentTime(&now);

    while (e) {
        // 只处理 未检查(0)
        if (e->status != 0) {
            e = e->next_global;
            continue;
        }

        // 解析 创造时间
        int y, mon, d, h, m, s;
        sscanf(e->create_time, "%d-%d-%d_%d:%d:%d", &y, &mon, &d, &h, &m, &s);

        long now_sec = now.year*365*86400 + now.month*30*86400 + now.day*86400
                     + now.hour*3600 + now.min*60;

        long exam_sec = y*365*86400 + mon*30*86400 + d*86400
                      + h*3600 + m*60;

        // 超过1小时 → 标记为 2=已过期
        if (now_sec - exam_sec > 3600) {
            e->status = 2;
        }

        e = e->next_global;
    }

    saveExamination(sys->exam_head);
}
// ===================== 药单自动过期（超过1小时作废） =====================
void autoMarkExpiredDrugOrder(AppSystem *sys) {
    if (!sys) return;

    DrugOrder *order = sys->order_head;
    DateTime now;
    getCurrentTime(&now);

    while (order) {
        // 只判断【待发药】的单子
        if (order->status == 0) {
            int y, mon, d, h, m, s;
            sscanf(order->create_time, "%d-%d-%d_%d:%d:%d", &y, &mon, &d, &h, &m, &s);

            long now_sec = now.year*365*86400 + now.month*30*86400 + now.day*86400
                         + now.hour*3600 + now.min*60;
            long order_sec = y*365*86400 + mon*30*86400 + d*86400
                           + h*3600 + m*60;

            if (now_sec - order_sec > 3600*24) {
                order->status = 2;
            }
        }
        order = order->next_global;
    }
    saveAllDrugData(sys);
}
