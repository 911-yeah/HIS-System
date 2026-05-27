#include <stdio.h>
#include "tool.h"

//输入工具,循环直到输入正确
int putin_int_retry() {
    int num, q;
    while (1) {
        q = scanf("%d", &num);
        int c=0;
        if (q == 1) {
            // 检查后面是否紧跟换行（确保没有多余字符）
            c = getchar();
            if (c == '\n' || c == EOF) return num;
            // 有尾随垃圾，继续清缓冲区并重试
        }
		while ((c = getchar()) != '\n' && c != EOF);
        printf("输入格式不正确，请重新输入：");
    }
}

float putin_float_retry()
{
    float num;
    int q;

    while (1) {
        q = scanf("%f", &num);

        int c;
        if (q == 1) {
            c = getchar();
            if (c == '\n' || c == EOF)
                return num;
            // 有尾随垃圾，清掉继续循环
            while (c != '\n' && c != EOF)
                c = getchar();
        } else {
            // scanf 失败，清缓冲区
            while ((c = getchar()) != '\n' && c != EOF);
        }

        printf("输入格式不正确，请重新输入：");
    }
}
// 辅助函数：安全读取字符串，支持回车跳过
void safe_input_str(const char* prompt, char* field, int max_len) {
    char buf[256];
    printf("%s [当前: %s] (回车跳过): ", prompt, field);

    // 清空输入缓冲区
    rewind(stdin);
    if (fgets(buf, sizeof(buf), stdin)) {
        if (buf[0] != '\n') {
            buf[strcspn(buf, "\n")] = 0; // 去掉换行符
            strncpy(field, buf, max_len - 1);
            field[max_len - 1] = '\0';
        }
    }
}
// 辅助函数：校验ID是否全为数字（防止非法字符导致死循环）
int is_valid_digit(const char* str) {
    if (*str == '\0') return 0;
    while (*str) {
        if (!isdigit(*str)) return 0;
        str++;
    }
    return 1;
}
// 辅助函数：安全读取整数，支持回车跳过
void safe_input_int(const char* prompt, int* field) {
    char buf[64];
    printf("%s [当前: %d] (回车跳过): ", prompt, *field);

    rewind(stdin); // 清空缓冲区
    if (fgets(buf, sizeof(buf), stdin)) {
        // 如果输入不是只有换行符
        if (buf[0] != '\n') {
            // 使用 atoi 或 sscanf 转换
            int val = atoi(buf);
            // 基础容错：如果输入的是非法字符（atoi返回0且输入不是'0'），可以根据需要处理
            *field = val;
        }
    }
}



//====================== 保存药品 ======================
void saveMedicine(Medicine* head)
{
    FILE *fp = fopen("txt/drugs.txt", "w");
    if (!fp) {
        return;
    }

    // 写表头
    fprintf(fp, "药品编号 通用名 商品名 别名 规格 单位 采购价 售价 库存 阈值 科室编号 是否处方 状态\n");

    Medicine *m = head;
    while (m != NULL) {
        fprintf(fp, "%4d %s %s %s %s %s %.2f %.2f %d %d %d %d %d\n",
                m->med_id,
                m->common_name,
                m->trade_name,
                m->alias,
                m->spec,
                m->unit,
                m->buy_price,
                m->sell_price,
                m->stock,
                m->threshold,
                m->dept_id,
                m->is_prescription,
                m->status);
        m = m->next;
    }

    fclose(fp);
}

// ====================== 保存发药主单 ======================
void saveDrugOrder(DrugOrder* head)
{
    FILE *fp = fopen("txt/drug_order.txt", "w");
    if (!fp) {
        return;
    }

    // 写表头
    fprintf(fp, "药单ID 挂号ID 患者ID 医生ID 开单时间 状态 发药人ID\n");

    DrugOrder *o = head;
    while (o != NULL) {
        fprintf(fp, "%d %d %d %d %s %d %d\n",
                o->do_id,
                o->reg_id,
                o->patient_id,
                o->doctor_id,
                o->create_time,
                o->status,
                o->staff_id);
        o = o->next_global;
    }

    fclose(fp);
}

// ====================== 保存发药明细 ======================
void saveDrugItem(DrugItem* head)
{
    FILE *fp = fopen("txt/drug_item.txt", "w");
    if (!fp) {
        return;
    }

    // 写表头
    fprintf(fp, "明细ID 药单ID 药品ID 数量 总价 发药时间 状态 发药人ID\n");

    DrugItem *item = head;
    while (item != NULL) {
        fprintf(fp, "%d %d %d %d %.2f %s %d %d\n",
                item->item_id,
                item->do_id,
                item->med_id,
                item->quantity,
                item->total_price,
                item->take_time,
                item->status,
                item->staff_id);
        item = item->next_global;
    }

    fclose(fp);
}

// ====================== 保存出入库记录 ======================
void saveStockLog(StockLog* head)
{
    FILE *fp = fopen("txt/stock_log.txt", "w");
    if (!fp) {
        return;
    }

    // 写表头
    fprintf(fp, "记录时间 药品编号 类型 业务类型 数量 单价 金额 操作员编号 批号\n");

    StockLog *log = head;
    while (log != NULL) {
        fprintf(fp, "%s %d %s %s %d %.2f %.2f %d %s\n",
                log->time,
                log->med_id,
                log->type,
                log->business,
                log->quantity,
                log->price,
                log->money,
                log->oper_id,
                log->batch);
        log = log->next;
    }

    fclose(fp);
}

// ====================== 保存所有药品相关数据 ======================
void saveAllDrugData(AppSystem *sys)
{
    if (!sys) return;
    saveMedicine(sys->med_head);
    saveDrugOrder(sys->order_head);
    saveDrugItem(sys->item_head);
    saveStockLog(sys->stock_log_head);
}
