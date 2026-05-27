#include "common.h"
#include "drug.h"
#include <stdio.h>
#include "tool.h"
#include "report.h" 
#include "time.h" 

Medicine* readMedicine()
{
    FILE* fp = fopen("txt/drugs.txt", "r");
    if (!fp) {
        printf("  【药品】数据加载失败\n");
        return NULL;
    }

    char line[1024];
    fgets(line, sizeof(line), fp);

    Medicine* head = NULL;

    while (fgets(line, sizeof(line), fp)) {
        Medicine* m = (Medicine*)malloc(sizeof(Medicine));
        // 只加这一段！功能不动
        if (!m) {
            printf("  【药品】节点创建失败\n");
            continue;
        }
        
        memset(m, 0, sizeof(Medicine));

        sscanf(line, "%d %s %s %s %s %s %f %f %d %d %d %d %d",
            &m->med_id,
            m->common_name,
            m->trade_name,
            m->alias,
            m->spec,
            m->unit,
            &m->buy_price,
            &m->sell_price,
            &m->stock,
            &m->threshold,
            &m->dept_id,
            &m->is_prescription,
            &m->status);

        m->next = NULL;
        m->next_dept = NULL;

        if (head == NULL) {
            head = m;
        } else {
            Medicine* tail = head;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = m;
        }
    }

    fclose(fp);
    printf("  【药品】数据加载完成\n");
    return head;
}

// ====================== 读取 发药主单 ======================
DrugOrder* readDrugOrder() {
    FILE* fp = fopen("txt/drug_order.txt", "r");
    if (!fp) {
        printf("  【发药主单】数据加载失败\n");
        return NULL;
    }

    char buf[1024];
    fgets(buf, sizeof(buf), fp);

    DrugOrder* head = NULL;
    DrugOrder* tail = NULL;

    while (fgets(buf, sizeof(buf), fp)) {
        DrugOrder* order = (DrugOrder*)malloc(sizeof(DrugOrder));
        if (!order) {
            printf("  【发药主单】节点创建失败\n");
            continue;
        }
        
        memset(order, 0, sizeof(DrugOrder));

        // 原来 6 个 → 现在改成 7 个，最后加 staff_id
        sscanf(buf, "%d %d %d %d %s %d %d",
            &order->do_id,
            &order->reg_id,
            &order->patient_id,
            &order->doctor_id,
            order->create_time,
            &order->status,
            &order->staff_id); // <--- 只加了这一句

        order->item_list = NULL;
        order->next_global = NULL;
        order->next_patient = NULL;
        order->next_doctor = NULL;

        if (!head) {
            head = order;
            tail = order;
        } else {
            tail->next_global = order;
            tail = order;
        }
    }

    fclose(fp);
    printf("  【发药主单】数据加载完成\n");
    return head;
}


// ====================== 读取 发药明细（带药品名） ======================
DrugItem* readDrugItem() {
    FILE* fp = fopen("txt/drug_item.txt", "r");
    if (!fp) {
        printf("  【发药明细】数据加载失败\n");
        return NULL;
    }

    char buf[1024];
    fgets(buf, sizeof(buf), fp);

    DrugItem* head = NULL;
    DrugItem* tail = NULL;

    while (fgets(buf, sizeof(buf), fp)) {
        DrugItem* item = (DrugItem*)malloc(sizeof(DrugItem));
        if (!item) {
            printf("  【发药明细】节点创建失败\n");
            continue;
        }
        
        memset(item, 0, sizeof(DrugItem));

        char drug_name[50];
        // 原来 8 个变量 → 现在 9 个，最后加 staff_id
        sscanf(buf, "%d %d %d %d %f %s %d %d",
            &item->item_id,
            &item->do_id,
            &item->med_id,
            &item->quantity,
            &item->total_price,
            item->take_time,
            &item->status,
            &item->staff_id);  // <-- 新增

        item->next_global = NULL;
        item->next_order = NULL;
        item->next_stuff = NULL;

        if (!head) {
            head = item;
            tail = item;
        } else {
            tail->next_global = item;
            tail = item;
        }
    }

    fclose(fp);
    printf("  【发药明细】数据加载完成\n");
    return head;
}
// ====================== 发药记录 完整绑定（无报错静默版）======================
void bindDrug(AppSystem *sys) {
    if (!sys) return;

    // ===================== 1. 清空所有旧绑定 =====================
    Patients *pat = sys->pat_head;
    while (pat) {
        pat->order_list = NULL;
        pat = pat->next;
    }

    Doctor *doc = sys->doc_head;
    while (doc) {
        doc->order_list = NULL;
        doc = doc->next;
    }

    MedicalStaff *staff = sys->staff_head;
    while (staff) {
        staff->item_list = NULL;  // 护士发药记录清空
        staff = staff->next;
    }

    // ===================== 2. 初始化药单自身 =====================
    DrugOrder *order = sys->order_head;
    while (order) {
        order->item_list = NULL;
        order->next_patient = NULL;
        order->next_doctor = NULL;
        order = order->next_global;
    }

    // ===================== 3. 绑定 DrugItem → DrugOrder =====================
    DrugItem *item = sys->item_head;
    while (item) {
        DrugOrder *o = sys->order_head;
        while (o) {
            if (o->do_id == item->do_id) {
                break;
            }
            o = o->next_global;
        }

        if (o) {
            item->next_order = o->item_list;
            o->item_list = item;
        }

        item = item->next_global;
    }

    // ===================== 4. 药单 → 患者 =====================
    order = sys->order_head;
    while (order) {
        pat = sys->pat_head;
        while (pat) {
            if (pat->id == order->patient_id) break;
            pat = pat->next;
        }

        if (pat) {
            order->next_patient = NULL; // 尾插法先置空
            if (pat->order_list == NULL) {
                pat->order_list = order;
            } else {
                DrugOrder *temp = pat->order_list;
                while (temp->next_patient) temp = temp->next_patient;
                temp->next_patient = order;
            }
        }
        order = order->next_global;
    }

    // ===================== 5. 药单 → 医生 =====================
    order = sys->order_head;
    while (order) {
        if (order->doctor_id <= 0) {
            order = order->next_global;
            continue;
        }

        doc = sys->doc_head;
        while (doc) {
            if (doc->id == order->doctor_id) break;
            doc = doc->next;
        }

        if (doc) {
            order->next_doctor = NULL; // 必须置空，防止形成环路
            if (doc->order_list == NULL) {
                doc->order_list = order;
            } else {
                DrugOrder *temp = doc->order_list;
                while (temp->next_doctor) temp = temp->next_doctor;
                temp->next_doctor = order;
            }
        }
        order = order->next_global;
    }

    // ===================== 6. 药单明细 → 护士 =====================
    item = sys->item_head;
    while (item) {
        if (item->status == 1 && item->staff_id > 0) {
            MedicalStaff *s = sys->staff_head;
            while (s && s->id != item->staff_id) s = s->next;

            if (s) {
                item->next_stuff = NULL;
                if (s->item_list == NULL) {
                    s->item_list = item;
                } else {
                    DrugItem *temp = s->item_list;
                    while (temp->next_stuff) temp = temp->next_stuff;
                    temp->next_stuff = item;
                }
            }
        }
        item = item->next_global;
    }
}
// ===================== 查看药品库存预警（按药品自身阈值）=====================
void showMedicineWarning(AppSystem *sys) {
    system("cls");
    printf("=========================================================\n");
    printf("||%-53s||\n", "                   药品库存预警记录");
    printf("||=====================================================||\n");
    printf("|| %-8s | %-16s | %-8s | %-10s ||\n", "药品ID", "通用名", "库存", "预警阈值");
    printf("||----------|------------------|----------|------------||\n");

    Medicine* m = sys->med_head;
    int count = 0;
    while (m) {
        // 每个药品用自己的警戒阈值
        if (m->stock < m->threshold) {
            count++;
            // 保持原有输出内容，仅包裹边框
            printf("|| %-8d | %-16.15s | %-8d | %-10d ||\n",
                m->med_id, m->common_name, m->stock, m->threshold);
        }
        m = m->next; //
    }

    if (count == 0) {
        printf("|| %-52s ||\n", "               所有药品库存正常！");
    } else {
        printf("||=====================================================||\n");
        char totalStr[50];
        sprintf(totalStr, "预警药品总数：%d 种", count);
        printf("|| %-52s ||\n", totalStr);
    }

    printf("=========================================================\n");
    system("pause");
}
// ===================== 查看所有发药信息（严格按你指定的函数名）=====================
void medicineShowAllOrders(AppSystem *sys) {
    system("cls");
    printf("=====================================================================================================\n");
    printf("||                                           所有发药记录                                          ||\n");
    printf("||=================================================================================================||\n");
    printf("|| 发药单ID | 患者ID | 医生ID | 发药人ID | 开单时间           | 状态                                ||\n");
    printf("||-------------------------------------------------------------------------------------------------||\n");

    DrugOrder* order = sys->order_head;
    int totalOrder = 0;

    while (order) {
        totalOrder++;
        // 保持原格式输出内容，左右加杠
        printf("|| %-8d | %-6d | %-6d | %-8d | %-18s | %-32d ||\n",
            order->do_id,
            order->patient_id,
            order->doctor_id,
            order->staff_id,
            order->create_time,
            order->status);

        // 打印明细
        DrugItem* item = order->item_list;
        if (item) {
            printf("||  ─ 药品明细：                                                                                 ||\n");
            printf("||      明细ID   药品ID   数量   总价      发药时间                                                ||\n");
            while (item) {
                printf("||      %-8d %-8d %-6d %-8.2f %-53s ||\n",
                    item->item_id,
                    item->med_id,
                    item->quantity,
                    item->total_price,
                    item->take_time);
                item = item->next_order;
            }
        } else {
            printf("||   ─ 无药品明细                                                                                 ||\n");
        }
        printf("||-------------------------------------------------------------------------------------------------||\n");
        order = order->next_global;
    }

    if (totalOrder == 0) {
        printf("||                                    暂无发药记录                                                 ||\n");
    } else {
        printf("||                                    共 %-3d 条发药记录                                            ||\n", totalOrder);
    }

    printf("=====================================================================================================\n");
    system("pause");
}

// ===================== 药品出入库管理（含时间查询、入库、出库）=====================
// 出入库管理（加上 Admin* self）
void medicineStockManager(AppSystem *sys, Admin* self) {
	while(1){
    system("cls");
    int c;
    printf("===========================================\n");
    printf("||            药品出入库管理             ||\n");
    printf("||=======================================||\n");
    printf("||  1. 查看全部出入库记录                ||\n");
    printf("||  2. 按时间范围查询记录                ||\n");
    printf("||  3. 药品入库（采购/盘盈/退货）        ||\n");
    printf("||  4. 药品出库（发药/报损/盘亏）        ||\n");
    printf("||  0. 返回                              ||\n");
    printf("===========================================\n");
    printf(" 请选择：");
    c=putin_int_retry();

    switch (c) {
        case 1: showAllStockLog(sys); break;
        case 2: queryStockLogByTime(sys); break;
        case 3: stockIn(sys, self); break;   // 加 self
		case 4: stockOut(sys, self); break;  // 加 self
        case 0: return;
        default: 
            printf("输入错误！\n");
            system("pause");
    }
	}
}

// -------------------------- 辅助函数：获取当前最大出入库记录ID --------------------------
// 获取下一个自增批号 B001、B002...
void getNextBatchNo(AppSystem *sys, char *batch) {
    int maxNum = 0;
    StockLog *log = sys->stock_log_head;

    while (log) {
        // 从 Bxxx 里提取数字
        if (log->batch[0] == 'B') {
            int num = atoi(log->batch + 1);
            if (num > maxNum) maxNum = num;
        }
        log = log->next;
    }

    // 生成新批号：最大号 +1
    sprintf(batch, "B%03d", maxNum + 1);
}

//入库 
void stockIn(AppSystem *sys, Admin* self) {
    system("cls");
    int med_id;
    Medicine *m = NULL;

	printf("\n ======================== 可选药品价目表 ======================== \n");
    printf("| ID   名称             售价    | ID   名称             售价     |\n");
    printf("|----------------------------------------------------------------|\n");
    
    Medicine *p = sys->med_head;
    int count = 0;
    while (p) {
        if (count % 2 == 0) printf("| "); // 行首加杠

        // 打印一个药品（限制名称显示长度为15）
        printf("%-4d %-16.15s %-7.2f", p->med_id, p->common_name, p->sell_price);
        count++;
        
        if (count % 2 == 0) printf(" |\n"); // 行尾加杠并换行
        else printf(" | "); // 中间分隔符
        
        p = p->next;
    }
    
    // 如果药品总数是奇数，需要手动补齐右侧边框
    if (count % 2 != 0) {
        printf("%-31s |\n", ""); // 补齐右侧空格和边框
    }
    printf("------------------------------------------------------------------\n");
    
    // 循环获取药品ID
    while (1) {
        printf("请输入药品ID (输入0返回): ");
        med_id = putin_int_retry();
        if (med_id == 0) return;

        m = sys->med_head;
        while (m && m->med_id != med_id) m = m->next;
        if (m) break;
        printf("× 错误：药品ID [%d] 不存在！\n", med_id);
    }

    // --- 使用 Y/N 方式确认药品信息 ---
    while (1) {
        printf("\n|====================================|\n");
    	printf("|| %-32s ||\n", "         待确认药品信息");
    	printf("||==================================||\n");
    	printf("|| 药品编号: %-22d ||\n", m->med_id);
    	printf("|| 药品名称: %-22s ||\n", m->common_name);
    	printf("|| 商品名称: %-22s ||\n", m->trade_name);
    	printf("|| 当前库存: %-22d ||\n", m->stock);
   		printf("|| 采购单价: %-18.2f 元 ||\n", m->buy_price);
    	printf("||==================================||\n");
        printf("  确认是此药品要入库吗？(Y/N)：");

        char confirm[10];
        scanf("%9s", confirm);

        if (confirm[0] == 'Y' || confirm[0] == 'y') break; // 确认成功
        if (confirm[0] == 'N' || confirm[0] == 'n') {
            printf(" 已取消入库操作 \n");
            system("pause");
            return;
        }
        printf(" 输入错误！请输入 Y 或 N \n");
    }

    StockLog *log = (StockLog*)malloc(sizeof(StockLog));
    memset(log, 0, sizeof(StockLog));

    // 循环选择业务类型
    while (1) {
        printf("\n====================================================\n");
    	printf("|| %-48s ||\n", "                录 入 入 库 信 息");
    	printf("||================================================||\n");
    	printf("||  业务类型 (1.采购 2.盘盈 3.退货):              ||\n");
    	printf("====================================================\n");
    	printf(" 请选择业务类型：");
        int t = putin_int_retry();
        if (t == 1) { strcpy(log->business, "采购入库"); break; }
        else if (t == 2) { strcpy(log->business, "盘盈入库"); break; }
        else if (t == 3) { strcpy(log->business, "退货入库"); break; }
        printf("× 错误：无效选项，请输入 1-3 \n");
    }

    printf("请输入入库数量: "); 
    log->quantity = putin_int_retry();

    // 数据绑定[cite: 10]
    log->med_id = m->med_id;
    log->oper_id = self->id;
    log->price = m->buy_price;
    log->money = log->price * log->quantity;
    strcpy(log->type, "入库");

    getNextBatchNo(sys, log->batch); 
    time_t ti = time(NULL);
    struct tm *tm_info = localtime(&ti);
    strftime(log->time, sizeof(log->time), "%Y-%m-%d %H:%M:%S", tm_info);

    m->stock += log->quantity;
    m->status = (m->stock < m->threshold) ? 1 : 0;

    // 尾插法
    log->next = NULL;
    if (sys->stock_log_head == NULL) {
        sys->stock_log_head = log;
    } else {
        StockLog *temp = sys->stock_log_head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = log;
    }

    printf("\n√ 入库成功！批号：%s | 当前库存：%d\n", log->batch, m->stock);
    saveAllDrugData(sys);
    system("pause");
}

//出库 
void stockOut(AppSystem *sys, Admin* self) {
    system("cls");
    int med_id;
    Medicine *m = NULL;

	printf("\n====================================================================\n");
    printf("|| %-62s ||\n", "                   可选药品价目表");
    printf("||================================================================||\n");
    printf("|| ID   名称             售价    | ID   名称             售价     ||\n");
    printf("||----------------------------------------------------------------||\n");
    
    Medicine *p = sys->med_head;
    int count = 0;
    while (p) {
        if (count % 2 == 0) printf("|| "); // 行首加双杠

        // 打印一个药品（限制名称显示长度为15）
        printf("%-4d %-16.15s %-7.2f", p->med_id, p->common_name, p->sell_price);
        count++;
        
        if (count % 2 == 0) printf(" ||\n"); // 行尾加双杠并换行
        else printf(" | "); // 中间分隔符
        
        p = p->next;
    }
    
    // 如果药品总数是奇数，需要手动补齐右侧空格和边框
    if (count % 2 != 0) {
        printf("%-31s ||\n", ""); 
    }
    printf("====================================================================\n");
    
    while (1) {
        printf("请输入药品ID (输入0返回): ");
        med_id = putin_int_retry();
        if (med_id == 0) return;

        m = sys->med_head;
        while (m && m->med_id != med_id) m = m->next;
        if (m) break;
        printf("× 错误：药品ID [%d] 不存在！\n", med_id);
    }

    // --- 使用 Y/N 方式确认 ---
    while (1) {
        printf("\n|====================================|\n");
    	printf("|| %-32s ||\n", "         待确认药品信息");
    	printf("||==================================||\n");
    	printf("|| 药品编号: %-22d ||\n", m->med_id);
    	printf("|| 药品名称: %-22s ||\n", m->common_name);
    	printf("|| 商品名称: %-22s ||\n", m->trade_name);
    	printf("|| 当前库存: %-22d ||\n", m->stock);
   		printf("|| 销售单价: %-18.2f 元 ||\n", m->sell_price);
    	printf("||==================================||\n");
        printf("||  确认是此药品要出库吗？(Y/N)：");

        char confirm[10];
        scanf("%9s", confirm);

        if (confirm[0] == 'Y' || confirm[0] == 'y') break;
        if (confirm[0] == 'N' || confirm[0] == 'n') {
            printf("|| 已取消出库操作 \n");
            system("pause");
            return;
        }
        printf("|| 输入错误！请输入 Y 或 N \n");
    }

    StockLog *log = (StockLog*)malloc(sizeof(StockLog));
    memset(log, 0, sizeof(StockLog));

    while (1) {
        printf("\n====================================================\n");
    	printf("|| %-48s ||\n", "                录 入 出 库 信 息");
    	printf("||================================================||\n");
    	printf("||  业务类型 (1.发药 2.报损 3.盘亏):              ||\n");
    	printf("====================================================\n");
    	printf(" 请选择业务类型：");
        int t = putin_int_retry();
        if (t == 1) { strcpy(log->business, "发药出库"); break; }
        else if (t == 2) { strcpy(log->business, "报损出库"); break; }
        else if (t == 3) { strcpy(log->business, "盘亏出库"); break; }
        printf("× 错误：无效选项 \n");
    }

    while (1) {
        printf("请输入出库数量: ");
        log->quantity = putin_int_retry();
        if (log->quantity > 0 && log->quantity <= m->stock) break;
        printf("× 错误：库存不足或数量非法！当前库存: %d \n", m->stock);
    }

    // 信息绑定[cite: 10]
    log->med_id = m->med_id;
    log->oper_id = self->id;
    log->price = m->sell_price;
    log->money = log->price * log->quantity;
    strcpy(log->type, "出库");

    getNextBatchNo(sys, log->batch); 
    time_t ti = time(NULL);
    struct tm *tm_info = localtime(&ti);
    strftime(log->time, sizeof(log->time), "%Y-%m-%d %H:%M:%S", tm_info);

    m->stock -= log->quantity;
    m->status = (m->stock < m->threshold) ? 1 : 0;

    // 尾插法
    log->next = NULL;
    if (sys->stock_log_head == NULL) {
        sys->stock_log_head = log;
    } else {
        StockLog *temp = sys->stock_log_head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = log;
    }

    printf("\n√ 出库成功！批号：%s | 当前库存：%d\n", log->batch, m->stock);
    saveAllDrugData(sys);
    system("pause");
}
// -------------------------- 显示全部 --------------------------
void showAllStockLog(AppSystem *sys) {
    system("cls");
    printf("=====================================================================================================================\n");
    printf("|| 时间                 药品ID   类型   业务         数量   单价      金额        操作员   批号                    ||\n");
    printf("||=================================================================================================================||\n");

    StockLog *log = sys->stock_log_head;
    int cnt = 0;
    while (log) {
        cnt++;
        // 保持原格式输出内容，左右加双杠，并使用占位符确保右侧边框对齐
        printf("|| %-20s %-8d %-6s %-12s %-6d %-8.2f %-10.2f %-8d %-22s ||\n",
            log->time, log->med_id, log->type, log->business,
            log->quantity, log->price, log->money, log->oper_id, log->batch);
        log = log->next;
    }
    
    if (cnt == 0) {
        printf("|| %-111s ||\n", "                                    无出入库记录");
    } else {
        char summary[100];
        sprintf(summary, "                                    共统计到 %d 条记录", cnt);
        printf("|| %-111s ||\n", summary);
    }
    
    printf("=====================================================================================================================\n");
    system("pause");
}

// -------------------------- 按时间范围查询 --------------------------
void queryStockLogByTime(AppSystem *sys) {
    system("cls");
    printf("===== 按时间查询 =====\n");
    char start[20], end[20];
    int sy, sm, sd, ey, em, ed;

    // 校验开始日期
    while (1) {
        printf("|| 开始日期 (例:2026-04-01)：");
        scanf("%s", start);
        // 尝试解析并检查解析出的参数个数是否为3
        if (sscanf(start, "%d-%d-%d", &sy, &sm, &sd) == 3 && 
            sm >= 1 && sm <= 12 && sd >= 1 && sd <= 31) {
            break; // 格式和基本数值合法，跳出循环
        }
        printf("|| [错误] 格式不正确或数值无效，请使用 YYYY-MM-DD 格式！\n");
    }

    // 校验结束日期
    while (1) {
        printf("|| 结束日期 (例:2026-04-15)：");
        scanf("%s", end);
        if (sscanf(end, "%d-%d-%d", &ey, &em, &ed) == 3 && 
            em >= 1 && em <= 12 && ed >= 1 && ed <= 31) {
            
            // 可选：检查结束日期是否早于开始日期
            if (ey < sy || (ey == sy && em < sm) || (ey == sy && em == sm && ed < sd)) {
                printf("|| [错误] 结束日期不能早于开始日期！\n");
                continue;
            }
            break; 
        }
        printf("|| [错误] 格式不正确或数值无效，请使用 YYYY-MM-DD 格式！\n");
    }
    
    system("cls");
    printf("=====================================================================================================================\n");
    printf("|| 时间范围：%s ~ %-82s ||\n", start, end);
    printf("||=================================================================================================================||\n");
    printf("|| 时间                 药品ID   类型   业务         数量   单价      金额        操作员   批号                    ||\n");
    printf("||=================================================================================================================||\n");

    StockLog *log = sys->stock_log_head;
    int cnt = 0;
    while (log) {
        // 保持原有的逻辑判断
        if (strstr(log->time, start) != NULL || 
           (strcmp(log->time, start) >= 0 && strcmp(log->time, end) <= 0)) {
            cnt++;
            // 保持原格式内容，左右加杠，调整占位符以确保边框对齐
            printf("|| %-20s %-8d %-6s %-12s %-6d %-8.2f %-10.2f %-8d %-22s ||\n",
                log->time, log->med_id, log->type, log->business,
                log->quantity, log->price, log->money, log->oper_id, log->batch);
        }
        log = log->next;
    }

    if (cnt == 0) {
        printf("|| %-111s ||\n", "                                    无匹配记录");
    } else {
        char summary[100];
        sprintf(summary, "                                    查询完成：共找到 %d 条记录", cnt);
        printf("|| %-111s ||\n", summary);
    }
    printf("=====================================================================================================================\n");
    system("pause");
}

// ===================== 药品信息 增 / 删 / 改（无保存，自动绑定科室）=====================
void medicineEditManager(AppSystem *sys) {
    system("cls");
    int choice;
    printf("===========================================\n");
    printf("||            药 品 信 息 管 理          ||\n");
    printf("||=======================================||\n");
    printf("||  1. 新增药品                          ||\n");
    printf("||  2. 删除药品                          ||\n");
    printf("||  3. 修改药品信息                      ||\n");
    printf("||---------------------------------------||\n");
    printf("||  0. 返回                              ||\n");
    printf("===========================================\n");
    printf("请选择：");
    choice=putin_int_retry();

    switch (choice) {
        case 1: addMedicine(sys); break;
        case 2: deleteMedicine(sys); break;
        case 3: modifyMedicine(sys); break;
        case 0: return;
        default: 
            printf("输入错误！\n"); 
            system("pause");
    }
}
// -------------------------- 1. 新增药品 (带严格校验与确认) --------------------------
void addMedicine(AppSystem *sys) {
    system("cls");
    Medicine *m = (Medicine*)malloc(sizeof(Medicine));
    memset(m, 0, sizeof(Medicine)); // 初始化内存

    printf("===== 新增药品 =====\n");

    // 1. 药品ID校验 (不能重复)
    while (1) {
        printf("药品ID (输入0取消): ");
        m->med_id = putin_int_retry();
        if (m->med_id == 0) { free(m); return; }
        
        Medicine *temp = sys->med_head;
        while (temp && temp->med_id != m->med_id) temp = temp->next;
        if (!temp) break;
        printf("× 错误：药品ID [%d] 已存在，请换一个 ID！\n", m->med_id);
    }

    printf("通用名称："); scanf("%49s", m->common_name);
    printf("商品名称："); scanf("%49s", m->trade_name);
    printf("别名 (无则输入0)："); scanf("%49s", m->alias);
    printf("规格："); scanf("%29s", m->spec);
    printf("单位："); scanf("%9s", m->unit);

    // 2. 数值合法性校验循环
    while (1) {
        printf("采购价："); m->buy_price = putin_float_retry();
        if (m->buy_price >= 0) break;
        printf("× 错误：采购价不能为负数，请重新输入！\n");
    }

    while (1) {
        printf("售价："); m->sell_price = putin_float_retry();
        if (m->sell_price >= 0) break;
        printf("× 错误：售价不能为负数，请重新输入！\n");
    }

    while (1) {
        printf("初始库存："); m->stock = putin_int_retry();
        if (m->stock >= 0) break;
        printf("× 错误：库存不能为负数，请重新输入！\n");
    }

    while (1) {
        printf("警戒阈值："); m->threshold = putin_int_retry();
        if (m->threshold >= 0) break;
        printf("× 错误：阈值不能为负数，请重新输入！\n");
    }

    while (1) {
        printf("归属科室ID (1-15)："); m->dept_id = putin_int_retry();
        if (m->dept_id >= 1 && m->dept_id <= 15) break;
        printf("× 错误：科室范围必须在 1-15 之间，请重新输入！\n");
    }

    while (1) {
        printf("是否处方药 (0-否, 1-是)："); m->is_prescription = putin_int_retry();
        if (m->is_prescription == 0 || m->is_prescription == 1) break;
        printf("× 错误：只能输入 0 或 1，请重新输入！\n");
    }
    m->status = (m->stock < m->threshold) ? 1 : 0;

    // --- 第三阶段：展示并最终确认 ---
    while (1) {
    printf("\n==========================================================\n");
    printf("|| %-52s ||\n", "              请 确 认 新 增 药 品 信 息");
    printf("||======================================================||\n");
    printf("|| 药品编号: %-10d | 药品别名: %-18s ||\n", m->med_id, m->alias);
    printf("|| 通 用 名: %-41s ||\n", m->common_name);
    printf("|| 商 品 名: %-41s ||\n", m->trade_name);
    printf("|| 规    格: %-10s | 单    位: %-18s ||\n", m->spec, m->unit);
    printf("|| 采 购 价: %-10.2f | 售    价: %-18.2f ||\n", m->buy_price, m->sell_price);
    printf("|| 当前库存: %-10d | 预警阈值: %-18d ||\n", m->stock, m->threshold);
    printf("|| 归属科室: %-10d | 是否处方: %-18s ||\n", 
           m->dept_id, m->is_prescription ? "是 (处方药)" : "否 (OTC)");
    printf("||======================================================||\n");
    printf(" 请确认信息无误 (Y/N)：");	
        char confirm[10];
        scanf("%9s", confirm);

        if (confirm[0] == 'N' || confirm[0] == 'n') {
            printf(" 已取消新增操作。\n");
            free(m);
            system("pause");
            return;
        }
        if (confirm[0] == 'Y' || confirm[0] == 'y') break;
        printf("× 输入错误！请输入 Y 或 N \n");
    }

    // 尾插法链表操作
    m->next = NULL;
    if (!sys->med_head) {
        sys->med_head = m;
    } else {
        Medicine *p = sys->med_head;
        while (p->next) p = p->next;
        p->next = m;
    }

    // 自动重新绑定科室逻辑
    bindMedicine(sys);

    // 持久化保存到文件[cite: 10]
    saveAllDrugData(sys);

    printf("√ 药品新增成功并已保存！\n");
    system("pause");
}

// -------------------------- 2. 删除药品 --------------------------
void deleteMedicine(AppSystem *sys) {
    system("cls");
    int id;
    printf("请输入要删除的药品ID (输入0返回): ");
    id = putin_int_retry();
    if (id == 0) return;

    Medicine *prev = NULL;
    Medicine *curr = sys->med_head;
    
    // 查找目标节点
    while (curr && curr->med_id != id) {
        prev = curr;
        curr = curr->next;
    }

    // 1. 检查药品是否存在
    if (!curr) {
        printf("× 错误：未找到药品ID [%d]！\n", id);
        system("pause");
        return;
    }

    // 2. 展示药品信息并进行 Y/N 确认
    while (1) {
       printf("\n==========================================================\n");
    	printf("|| %-55s ||\n", "              待 删 除 药 品");
    	printf("|| ID: %-10d | 通用名: %-26s ||\n", curr->med_id, curr->common_name);
    	printf("|| 商品名: %-10s | 规  格: %-26s ||\n", curr->trade_name, curr->spec);
    	printf("|| 当前库存: %-8d | 归属科室: %-24d ||\n", curr->stock, curr->dept_id);
    	printf("==========================================================\n");
    	printf("  确定要永久删除该药品吗？(Y/N)：                     \n");

        char confirm[10];
        scanf("%9s", confirm);

        if (confirm[0] == 'N' || confirm[0] == 'n') {
            printf(" 已取消删除操作。\n");
            system("pause");
            return;
        }
        if (confirm[0] == 'Y' || confirm[0] == 'y') {
            break; // 跳出循环执行删除逻辑
        }
        printf("× 输入错误！请输入 Y 确认删除，或 N 取消。\n");
    }

    // 3. 执行删除节点逻辑
    if (!prev) 
        sys->med_head = curr->next; // 删除的是头节点
    else 
        prev->next = curr->next; // 删除的是中间或尾节点

    free(curr); // 释放内存

    // 4. 重新绑定科室关系并持久化保存
    bindMedicine(sys); 
    saveAllDrugData(sys); // 确保删除后的结果同步到文件

    printf("√ 删除成功！\n");
    system("pause");
}

// -------------------------- 3. 修改药品 (带严格校验) --------------------------
void modifyMedicine(AppSystem *sys) {
    system("cls");
    int id;
    printf("请输入要修改的药品ID (输入0返回): ");
    id = putin_int_retry();
    if (id == 0) return;

    Medicine *m = sys->med_head;
    while (m && m->med_id != id) m = m->next;

    if (!m) {
        printf("× 错误：药品不存在！\n");
        system("pause");
        return;
    }

    // --- 第一阶段：确认目标药品 ---
    while (1) {
        printf("\n============================================================\n");
    	printf("|| %-54s ||\n", "              待 修 改 药 品 原 信 息");
    	printf("||========================================================||\n");
    	printf("|| 编号: %-10d | 别名: %-26s ||\n", m->med_id, m->alias);
    	printf("|| 名称: %s (%s) \n", m->common_name, m->trade_name);
    	printf("|| 规格: %-10s | 单位: %-26s ||\n", m->spec, m->unit);
    	printf("|| 进价: %-10.2f | 售价: %-26.2f ||\n", m->buy_price, m->sell_price);
    	printf("|| 库存: %-10d | 阈值: %-26d ||\n", m->stock, m->threshold);
    	printf("|| 科室: %-10d | 类型: %-26s ||\n", 
           m->dept_id, m->is_prescription ? "处方药" : "非处方药(OTC)");
    	printf("||========================================================||\n");
        printf("|| 确认要修改此药品吗？(Y/N)：");
        char confirm[10];
        scanf("%9s", confirm);
        if (confirm[0] == 'N' || confirm[0] == 'n') return;
        if (confirm[0] == 'Y' || confirm[0] == 'y') break;
        printf("× 输入错误，请输入 Y 或 N。\n");
    }

    printf("\n提示：输入 -1 表示不修改该项内容\n");
    char temp_str[50];
    float temp_float;
    int temp_int;

    // 1. 字符串类修改 (通用名、商品名、别名、规格、单位)
    printf("新通用名 (%s)：", m->common_name);
    scanf("%49s", temp_str);
    if (strcmp(temp_str, "-1") != 0) strcpy(m->common_name, temp_str);

    printf("新商品名 (%s)：", m->trade_name);
    scanf("%49s", temp_str);
    if (strcmp(temp_str, "-1") != 0) strcpy(m->trade_name, temp_str);
    
    printf("新别名 (%s) [-1保持 / 0 无别名]：", m->alias);
    scanf("%49s", temp_str);
    
    if (strcmp(temp_str, "-1") != 0) {
        if (strcmp(temp_str, "0") == 0) {
            strcpy(m->alias, "无别名"); // 或者使用 strcpy(m->alias, ""); 清空
        } else {
            strcpy(m->alias, temp_str);
        }
    }

    printf("新规格 (%s)：", m->spec);
    scanf("%29s", temp_str);
    if (strcmp(temp_str, "-1") != 0) strcpy(m->spec, temp_str);

    printf("新单位 (%s)：", m->unit);
    scanf("%9s", temp_str);
    if (strcmp(temp_str, "-1") != 0) strcpy(m->unit, temp_str);

    // 2. 采购价校验 (不可小于0且不为-1)
    while (1) {
        printf("新采购价 (%.2f)：", m->buy_price);
        temp_float = putin_float_retry();
        if (temp_float == -1.0f) break; 
        if (temp_float >= 0) { m->buy_price = temp_float; break; }
        printf("× 错误：价格不能小于0，请重新输入！\n");
    }

    // 3. 售价校验 (不可小于0且不为-1)
    while (1) {
        printf("新售价 (%.2f)：", m->sell_price);
        temp_float = putin_float_retry();
        if (temp_float == -1.0f) break;
        if (temp_float >= 0) { m->sell_price = temp_float; break; }
        printf("× 错误：售价不能小于0，请重新输入！\n");
    }

    // 4. 库存校验 (不可小于0且不为-1)
    while (1) {
        printf("新库存 (%d)：", m->stock);
        temp_int = putin_int_retry();
        if (temp_int == -1) break;
        if (temp_int >= 0) { m->stock = temp_int; break; }
        printf("× 错误：库存数量不能为负，请重新输入！\n");
    }

    // 5. 阈值校验 (不可小于0且不为-1)
    while (1) {
        printf("新阈值 (%d)：", m->threshold);
        temp_int = putin_int_retry();
        if (temp_int == -1) break;
        if (temp_int >= 0) { m->threshold = temp_int; break; }
        printf("× 错误：警戒阈值不能为负，请重新输入！\n");
    }

    // 6. 科室ID校验 (范围 1-15)
    while (1) {
        printf("新科室ID (1-15, 当前:%d)：", m->dept_id);
        temp_int = putin_int_retry();
        if (temp_int == -1) break;
        if (temp_int >= 1 && temp_int <= 15) { m->dept_id = temp_int; break; }
        printf("× 错误：科室范围必须在 1-15 之间，请重新输入！\n");
    }

    // 7. 处方属性校验 (0 或 1)
    while (1) {
        printf("处方属性 (0-非处方, 1-处方, 当前:%d)：", m->is_prescription);
        temp_int = putin_int_retry();
        if (temp_int == -1) break;
        if (temp_int == 0 || temp_int == 1) { m->is_prescription = temp_int; break; }
        printf("× 错误：处方属性只能输入 0 或 1，请重新输入！\n");
    }

    // --- 第三阶段：最终保存确认 ---
    while (1) {
        printf("\n|| 确认保存上述修改吗？(Y/N)：");
        char confirm[10];
        scanf("%9s", confirm);
        if (confirm[0] == 'Y' || confirm[0] == 'y') {
            m->status = (m->stock < m->threshold) ? 1 : 0; // 自动刷新预警状态
            bindMedicine(sys); // 重新建立科室链表索引
            saveAllDrugData(sys); // 同步到磁盘文件[cite: 10, 12]
            printf("√ 修改已成功保存！\n");
            break;
        }
        if (confirm[0] == 'N' || confirm[0] == 'n') {
            printf("!! 修改已放弃。\n");
            break;
        }
        printf("× 输入错误，请输入 Y 或 N。\n");
    }
    system("pause");
}

// ===================== 多维度查询药品（编号 / 模糊查询 / 查看全部）=====================
void medicineSearchMulti(AppSystem *sys) {
    system("cls");
    int type;
    printf("===========================================\n");
    printf("||            药 品 多 维 度 查 询          ||\n");
    printf("||=======================================||\n");
    printf("||  1. 按药品编号精确查询                ||\n");
    printf("||  2. 按药品名称模糊查询                ||\n");
    printf("||  3. 查看所有药品                      ||\n");
    printf("||---------------------------------------||\n");
    printf("||  0. 返回                              ||\n");
    printf("===========================================\n");
    printf(" 请选择查询方式：");
    type=putin_int_retry();
	
	if(type==0)  return;
	 
    system("cls");
    printf("======================================================================================\n");
    printf("ID\t名称\t\t规格\t单位\t售价\t库存\t阈值\t状态\n");
    printf("--------------------------------------------------------------------------------------\n");

    Medicine *m = sys->med_head;
    int found = 0;

    if (type == 1) {
        // 精确查询：编号
        int targetId;
        printf("请输入要查询的药品编号：");
        targetId=putin_int_retry();

        while (m) {
            if (m->med_id == targetId) {
                char statusStr[10];
                strcpy(statusStr, (m->status == 0) ? "正常" : "预警");
                printf("%d\t%s\t%s\t%s\t%.2f\t%d\t%d\t%s\n",
                       m->med_id, m->common_name, m->spec, m->unit,
                       m->sell_price, m->stock, m->threshold, statusStr);
                found = 1;
                break;
            }
            m = m->next;
        }
        if (!found) printf("未找到编号为 %d 的药品\n", targetId);

    } else if (type == 2) {
        // 模糊查询：名称
        char key[50];
        printf("请输入药品名称关键词：");
        scanf("%s", key);

        while (m) {
            if (strstr(m->common_name, key) != NULL
         	|| strstr(m->trade_name, key) != NULL
        	|| strstr(m->alias, key) != NULL) {
                char statusStr[10];
                strcpy(statusStr, (m->status == 0) ? "正常" : "预警");
                printf("%d\t%s\t%s\t%s\t%s\t%s\t%.2f\t%d\t%d\t%s\n",
                       m->med_id, m->common_name, m->trade_name,m->alias,m->spec, m->unit,
                       m->sell_price, m->stock, m->threshold, statusStr);
                found++;
            }
            m = m->next;
        }
        if (found == 0) printf("未找到包含「%s」的药品\n", key);

    } else if (type == 3) {
        // ? 查看所有药品（原来的功能完整保留）
        while (m) {
            char statusStr[10];
            strcpy(statusStr, (m->status == 0) ? "正常" : "预警");
            printf("%d\t%s\t%s\t%s\t%.2f\t%d\t%d\t%s\n",
                   m->med_id, m->common_name, m->spec, m->unit,
                   m->sell_price, m->stock, m->threshold, statusStr);
            found++;
            m = m->next;
        }
        if (found == 0) printf("暂无药品数据\n");
    }

    printf("======================================================================================\n");
    system("pause");
}
