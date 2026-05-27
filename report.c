#include "report.h"
#include "tool.h"
#include <time.h>


static const char* reportDeptName(AppSystem *sys, int dept_id)
{
    Department *dept = sys ? sys->dept_head : NULL;
    while (dept) {
        if (dept->dept_id == dept_id) return dept->dept_name;
        dept = dept->next;
    }
    return "未知科室";
}

static Medicine* reportFindMedicine(AppSystem *sys, int med_id)
{
    Medicine *med = sys ? sys->med_head : NULL;
    while (med) {
        if (med->med_id == med_id) return med;
        med = med->next;
    }
    return NULL;
}
static int reportCountDeptDoctors(AppSystem *sys, int dept_id)
{
    int count = 0;
    Doctor *doc = sys ? sys->doc_head : NULL;
    while (doc) {
        if (doc->dept_id == dept_id) count++;
        doc = doc->next;
    }
    return count;
}

static int reportCountDeptBeds(AppSystem *sys, int dept_id)
{
    int total = 0;
    Ward *ward = sys ? sys->ward_head : NULL;
    while (ward) {
        if (ward->dept_id == dept_id) total += ward->total_bed;
        ward = ward->next;
    }
    return total;
}

static int reportCountDeptUsedBeds(AppSystem *sys, int dept_id)
{
    int used = 0;
    Bed *bed = sys ? sys->bed_head : NULL;
    while (bed) {
        Ward *ward = sys->ward_head;
        while (ward && ward->ward_id != bed->ward_id) ward = ward->next;
        if (ward && ward->dept_id == dept_id && bed->status == 2) used++;
        bed = bed->next;
    }
    return used;
}

static int reportCountDeptBedByStatus(AppSystem *sys, int dept_id, int status)
{
    int count = 0;
    Bed *bed = sys ? sys->bed_head : NULL;
    while (bed) {
        Ward *ward = sys->ward_head;
        while (ward && ward->ward_id != bed->ward_id) ward = ward->next;
        if (ward && ward->dept_id == dept_id && bed->status == status) count++;
        bed = bed->next;
    }
    return count;
}

static void reportGetBedTotals(AppSystem *sys, int *total, int *used, int *freeBeds, int *cleanBeds)
{
    Ward *ward = sys ? sys->ward_head : NULL;
    Bed *bed = sys ? sys->bed_head : NULL;
    *total = 0;
    *used = 0;
    *freeBeds = 0;
    *cleanBeds = 0;
    while (ward) {
        *total += ward->total_bed;
        ward = ward->next;
    }
    while (bed) {
        if (bed->status == 1) (*freeBeds)++;
        else if (bed->status == 2) (*used)++;
        else (*cleanBeds)++;
        bed = bed->next;
    }
}

static int reportDeptOutpatient(AppSystem *sys, int dept_id)
{
    int count = 0;
    Registration *reg = sys ? sys->reg_head : NULL;
    while (reg) {
        if (reg->dept_id == dept_id) count++;
        reg = reg->next_global;
    }
    return count;
}

static int reportDeptConsult(AppSystem *sys, int dept_id)
{
    int count = 0;
    Consultation *consult = sys ? sys->consult_head : NULL;
    while (consult) {
        if (consult->dept_id == dept_id) count++;
        consult = consult->next_global;
    }
    return count;
}

static int reportDeptHospital(AppSystem *sys, int dept_id)
{
    int count = 0;
    Hospitalization *hosp = sys ? sys->hosp_head : NULL;
    while (hosp) {
        if (hosp->dept_id == dept_id) count++;
        hosp = hosp->next_global;
    }
    return count;
}

static float reportTotalFee(AppSystem *sys)
{
    float total = 0.0f;
    Registration *reg = sys ? sys->reg_head : NULL;
    Examination *exam = sys ? sys->exam_head : NULL;
    Hospitalization *hosp = sys ? sys->hosp_head : NULL;

    while (reg) {
        total += reg->reg_fee;
        reg = reg->next_global;
    }
    while (exam) {
        total += exam->exam_fee;
        exam = exam->next_global;
    }
    while (hosp) {
        total += hosp->hosp_fee;
        hosp = hosp->next_global;
    }
    return total;
}

static void reportPrintOperationAdvice(double bedRate, int outpatientTotal, int inpatientTotal, int cleanBeds)
{
    printf("\n---------------- 管理建议 ----------------\n");
    if (bedRate >= 90.0) {
        printf("1. 床位使用率%.1f%%，床位压力高，建议临时加床或跨科调配。\n", bedRate);
    } else if (bedRate >= 75.0) {
        printf("1. 床位使用率%.1f%%，接近饱和，建议提前安排出入院节奏。\n", bedRate);
    } else {
        printf("1. 床位使用率%.1f%%，当前床位资源可支撑正常住院安排。\n", bedRate);
    }

    if (cleanBeds > 0) {
        printf("2. 存在%d张待清理床位，建议优先安排清洁以提高可用床位。\n", cleanBeds);
    } else {
        printf("2. 暂无待清理床位，床位周转状态良好。\n");
    }

    if (outpatientTotal > inpatientTotal * 3) {
        printf("3. 门诊量明显高于住院量，建议优化挂号和分诊效率。\n");
    } else {
        printf("3. 门诊与住院业务结构相对平稳，可继续观察趋势。\n");
    }
}

static void reportPause(void)
{
    system("pause");
}

void showHospitalReport(AppSystem *sys)
{
    int mode, totalBeds, usedBeds, freeBeds, cleanBeds;
    int outpatientTotal = 0, inpatientTotal = 0, deptCount = 0;
    float totalFee;
    double bedRate;
    Department *dept;

    system("cls");
    printf("================ 全院运营统计报表 ================\n");
    printf("1. 数值展示\n");
    printf("2. 表格展示\n");
    printf("请选择展示方式：");
    mode = putin_int_retry();
    system("cls");

    if (!sys) {
        printf("系统数据为空！\n");
        reportPause();
        return;
    }

    totalFee = reportTotalFee(sys);
    reportGetBedTotals(sys, &totalBeds, &usedBeds, &freeBeds, &cleanBeds);
    bedRate = totalBeds > 0 ? usedBeds * 100.0 / totalBeds : 0.0;
    dept = sys->dept_head;
    while (dept) {
        outpatientTotal += reportDeptOutpatient(sys, dept->dept_id);
        inpatientTotal += reportDeptHospital(sys, dept->dept_id);
        deptCount++;
        dept = dept->next;
    }

    printf("统计口径：挂号、住院、检查、床位等核心运营数据汇总。\n");
    printf("床位结构：总床位%d，占用%d，空闲%d，待清理%d，使用率%.1f%%。\n\n",
           totalBeds, usedBeds, freeBeds, cleanBeds, bedRate);

    if (mode == 1) {
        printf("================ 全院运营统计报表（数值） ================\n");
        printf("诊疗费用总额：%.2f 元\n", totalFee);
        printf("门诊挂号总量：%d 人次\n", outpatientTotal);
        printf("住院记录总量：%d 人次\n", inpatientTotal);
        printf("床位使用率：%.2f%%（%d/%d）\n", bedRate, usedBeds, totalBeds);
        printf("科室总数：%d 个\n", deptCount);
    } else {
        printf("================ 全院运营统计报表（表格） ================\n");
        printf("%-6s %-14s %-10s %-10s %-10s %-10s %-10s\n", "科室ID", "科室名称", "门诊量", "住院量", "床位数", "占用数", "使用率");
        printf("--------------------------------------------------------------------------\n");
        dept = sys->dept_head;
        while (dept) {
            int beds = reportCountDeptBeds(sys, dept->dept_id);
            int used = reportCountDeptUsedBeds(sys, dept->dept_id);
            double rate = beds > 0 ? used * 100.0 / beds : 0.0;
            printf("%-6d %-14s %-10d %-10d %-10d %-10d %-9.1f%%\n",
                   dept->dept_id, dept->dept_name,
                   reportDeptOutpatient(sys, dept->dept_id),
                   reportDeptHospital(sys, dept->dept_id),
                   beds, used, rate);
            dept = dept->next;
        }
        printf("--------------------------------------------------------------------------\n");
        printf("费用总额：%.2f 元  整体床位利用率：%.2f%%\n", totalFee, bedRate);
    }
    reportPrintOperationAdvice(bedRate, outpatientTotal, inpatientTotal, cleanBeds);
    reportPause();
}

void showDepartmentReport(AppSystem *sys)
{
    int mode;
    Department *dept;
    system("cls");
    printf("================ 科室专项统计报表 ================\n");
    printf("1. 数值展示\n");
    printf("2. 表格展示\n");
    printf("请选择展示方式：");
    mode = putin_int_retry();
    system("cls");

    if (!sys) {
        printf("系统数据为空！\n");
        reportPause();
        return;
    }

    if (mode == 1) {
        printf("================ 科室专项统计（数值） ================\n");
        dept = sys->dept_head;
        while (dept) {
            int outpatient = reportDeptOutpatient(sys, dept->dept_id);
            int inpatient = reportDeptHospital(sys, dept->dept_id);
            int beds = reportCountDeptBeds(sys, dept->dept_id);
            int used = reportCountDeptUsedBeds(sys, dept->dept_id);
            int freeBeds = reportCountDeptBedByStatus(sys, dept->dept_id, 1);
            int cleanBeds = reportCountDeptBedByStatus(sys, dept->dept_id, 3);
            int doctors = reportCountDeptDoctors(sys, dept->dept_id);
            int consults = reportDeptConsult(sys, dept->dept_id);
            double rate = beds > 0 ? used * 100.0 / beds : 0.0;
            printf("\n【%s】\n", dept->dept_name);
            printf("门诊挂号：%d 人次\n", outpatient);
            printf("实际看诊：%d 人次\n", consults);
            printf("住院记录：%d 人次\n", inpatient);
            printf("医生数量：%d 人\n", doctors);
            printf("床位情况：总床位%d，占用%d，空闲%d，待清理%d，使用率%.1f%%\n",
                   beds, used, freeBeds, cleanBeds, rate);
        
            if (rate >= 90.0) printf("建议：床位压力高，建议优先调配床位。\n");
            else if (rate >= 75.0) printf("建议：床位接近饱和，建议关注后续入院安排。\n");
            else printf("建议：科室床位资源相对稳定。\n");
            dept = dept->next;
        }
    } else {
        printf("================ 科室专项统计（表格） ================\n");
        printf("%-6s %-14s %-8s %-8s %-8s %-8s %-8s %-8s %-8s\n", "ID", "科室", "医生", "挂号", "看诊", "住院", "床位", "占用", "使用率");
        printf("--------------------------------------------------------------------------------\n");
        dept = sys->dept_head;
        while (dept) {
            int beds = reportCountDeptBeds(sys, dept->dept_id);
            int used = reportCountDeptUsedBeds(sys, dept->dept_id);
            double rate = beds > 0 ? used * 100.0 / beds : 0.0;
            printf("%-6d %-14s %-8d %-8d %-8d %-8d %-8d %-8d %-7.1f%%\n",
                   dept->dept_id, dept->dept_name,
                   reportCountDeptDoctors(sys, dept->dept_id),
                   reportDeptOutpatient(sys, dept->dept_id),
                   reportDeptConsult(sys, dept->dept_id),
                   reportDeptHospital(sys, dept->dept_id),
                   beds,
                   used,
                   rate);
            dept = dept->next;
        }
    }
    reportPause();
}


// ===================== 数据分析：药品库存明细 =====================
void reportMedicineInventoryDetail(AppSystem *sys)
{
    while (1) {
        int mode, totalKinds = 0, lowKinds = 0, emptyKinds = 0, totalStock = 0;
        Medicine *med;
        system("cls");
        printf("================ 药品库存明细报表 ================\n");
        printf("1. 数值展示\n");
        printf("2. 表格展示\n");
        printf("0. 返回\n");
        printf("请选择展示方式：");
        mode = putin_int_retry();

        if (mode != 1 && mode != 2 && mode != 0) {
            printf("输入错误\n");
            reportPause();
            continue;
        }
        if (mode == 0) return;
        system("cls");

        med = sys ? sys->med_head : NULL;
        while (med) {
            totalKinds++;
            totalStock += med->stock;
            if (med->stock < med->threshold) lowKinds++;
            if (med->stock <= 0) emptyKinds++;
            med = med->next;
        }

        if (mode == 1) {
            printf("================ 药品库存明细报表（数值） ================\n");
            printf("药品品种数：%d 种\n", totalKinds);
            printf("库存总数量：%d 件\n", totalStock);
            printf("低于阈值药品（预警）：%d 种\n", lowKinds);
            printf("缺货药品（库存为0）：%d 种\n", emptyKinds);
        } else {
            printf("================ 药品库存明细报表（表格） ================\n");
            printf("%-6s %-16s %-10s %-14s %-8s %-10s %-10s\n",
                   "药品ID", "药品名称", "库存数量", "所属科室", "阈值", "预警状态", "是否缺货");
            printf("--------------------------------------------------------------------------------\n");
            med = sys ? sys->med_head : NULL;
            while (med) {
                const char *warning = "正常";
                if (med->stock <= 0) warning = "缺货";
                else if (med->stock < med->threshold) warning = "低于阈值";
                printf("%-6d %-16s %-10d %-14s %-8d %-10s %-10s\n",
                       med->med_id, med->common_name, med->stock,
                       reportDeptName(sys, med->dept_id), med->threshold,
                       warning, med->stock <= 0 ? "是" : "否");
                med = med->next;
            }
            printf("--------------------------------------------------------------------------------\n");
            printf("品种数：%d  库存总量：%d  阈值预警：%d  缺货：%d\n",
                   totalKinds, totalStock, lowKinds, emptyKinds);
        }
        reportPause();
    }
}

// ===================== 数据分析：药品消耗量分析 =====================
void reportMedicineConsumptionAnalysis(AppSystem *sys)
{
    int choice;
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int year = t->tm_year + 1900;
    int mon = t->tm_mon + 1;
    char today[12], start_date[12];
    sprintf(today, "%04d-%02d-%02d", year, mon, t->tm_mday);

    system("cls");
    printf("查询范围：1.本月  2.最近三个月  3.全部记录\n");
    printf("请选择：");
    choice = putin_int_retry();

    if (choice == 1) {
        sprintf(start_date, "%04d-%02d-01", year, mon);
    } else if (choice == 2) {
        time_t start = now - 90 * 24 * 3600;
        struct tm *ts = localtime(&start);
        sprintf(start_date, "%04d-%02d-%02d", ts->tm_year + 1900, ts->tm_mon + 1, ts->tm_mday);
    } else if (choice == 3) {
        strcpy(start_date, "2000-01-01");
    } else {
        printf("输入错误\n");
        reportPause();
        return;
    }

    system("cls");
    printf("================ 药品消耗量分析报表 ================\n");
    printf("查询范围：%s 至 %s\n", start_date, today);
    printf("%-6s %-16s %-10s %-10s %-10s %-10s\n",
           "药品ID", "药品名称", "入库量", "出库量", "消耗比", "判断");
    printf("--------------------------------------------------------------------------\n");

    Medicine *med = sys ? sys->med_head : NULL;
    int warn_fast = 0, warn_slow = 0, normal = 0;
    while (med) {
        int total_in = 0, total_out = 0, result;
        double ratio = -1;
        StockLog *log = sys ? sys->stock_log_head : NULL;
        while (log) {
            if (strcmp(log->time, start_date) >= 0 && log->med_id == med->med_id) {
                if (strcmp(log->type, "入库") == 0) total_in += log->quantity;
                else if (strcmp(log->type, "出库") == 0) total_out += log->quantity;
            }
            log = log->next;
        }

        if (total_in == 0) {
            if (total_out == 0) result = -1;
            else { result = 0; ratio = 999; warn_fast++; }
        } else {
            ratio = (double)total_out / total_in;
            if (ratio > 0.9) { result = 0; warn_fast++; }
            else if (ratio < 0.6) { result = 1; warn_slow++; }
            else { result = 2; normal++; }
        }

        printf("%-6d %-16s %-10d %-10d ", med->med_id, med->common_name, total_in, total_out);
        if (ratio >= 0) printf("%-10.2lf", ratio);
        else printf("%-10s", "-");
        switch (result) {
            case -1: printf("无记录\n"); break;
            case 0:  printf("消耗过快\n"); break;
            case 1:  printf("消耗过慢\n"); break;
            case 2:  printf("正常\n"); break;
        }
        med = med->next;
    }
    printf("--------------------------------------------------------------------------\n");
    printf("统计：消耗过快 %d | 消耗过慢 %d | 正常 %d\n", warn_fast, warn_slow, normal);
    reportPause();
}

// ===================== 数据分析：药品出入库流水 =====================
void reportMedicineFlowAnalysis(AppSystem *sys)
{
    int mode, choice, inQty = 0, outQty = 0;
    float inMoney = 0.0f, outMoney = 0.0f;
    char today[12], start_date[12];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int year = t->tm_year + 1900;
    int mon = t->tm_mon + 1;
    sprintf(today, "%04d-%02d-%02d", year, mon, t->tm_mday);

    system("cls");
    printf("查询范围：1.本月  2.最近三个月  3.全部记录\n");
    printf("请选择：");
    choice = putin_int_retry();
    if (choice == 1) {
        sprintf(start_date, "%04d-%02d-01", year, mon);
    } else if (choice == 2) {
        time_t start = now - 90 * 24 * 3600;
        struct tm *ts = localtime(&start);
        sprintf(start_date, "%04d-%02d-%02d", ts->tm_year + 1900, ts->tm_mon + 1, ts->tm_mday);
    } else if (choice == 3) {
        strcpy(start_date, "2000-01-01");
    } else {
        printf("输入错误\n");
        reportPause();
        return;
    }

    system("cls");
    printf("================ 药品出入库流水报表 ================\n");
    printf("1. 数值展示\n");
    printf("2. 表格展示\n");
    printf("请选择展示方式：");
    mode = putin_int_retry();
    if (mode != 1 && mode != 2) {
        printf("输入错误\n");
        reportPause();
        return;
    }
    system("cls");

    StockLog *log = sys ? sys->stock_log_head : NULL;
    while (log) {
        if (strcmp(log->time, start_date) >= 0) {
            if (strcmp(log->type, "入库") == 0) {
                inQty += log->quantity;
                inMoney += log->money;
            } else if (strcmp(log->type, "出库") == 0) {
                outQty += log->quantity;
                outMoney += log->money;
            }
        }
        log = log->next;
    }

    if (mode == 1) {
        printf("================ 药品出入库流水报表（数值） ================\n");
        printf("查询范围：%s 至 %s\n", start_date, today);
        printf("入库总数量：%d 件，入库总金额：%.2f 元\n", inQty, inMoney);
        printf("出库总数量：%d 件，出库总金额：%.2f 元\n", outQty, outMoney);
        printf("净库存变化：%+d 件\n", inQty - outQty);
    } else {
        printf("================ 药品出入库流水报表（表格） ================\n");
        printf("查询范围：%s 至 %s\n", start_date, today);
        printf("%-20s %-6s %-14s %-8s %-10s %-10s %-8s\n",
               "时间", "药品ID", "药品名称", "类型", "数量", "金额", "操作员");
        printf("--------------------------------------------------------------------------------\n");
        log = sys ? sys->stock_log_head : NULL;
        while (log) {
            if (strcmp(log->time, start_date) >= 0) {
                Medicine *med = reportFindMedicine(sys, log->med_id);
                printf("%-20s %-6d %-14s %-8s %-10d %-10.2f %-8d\n",
                       log->time, log->med_id,
                       med ? med->common_name : "未知药品",
                       log->type, log->quantity, log->money, log->oper_id);
            }
            log = log->next;
        }
        printf("--------------------------------------------------------------------------------\n");
        printf("入库：%d件/%.2f元  出库：%d件/%.2f元\n", inQty, inMoney, outQty, outMoney);
    }
    reportPause();
}
void adminReportMenu(AppSystem *sys)
{
    int choice;
    while (1) {
        system("cls");
        printf("=====================================================\n");
        printf("              核心数据统计与报表生成\n");
        printf("=====================================================\n");
        printf("  1. 全院综合统计\n");
        printf("  2. 科室专项统计\n");
        printf("  3. 药品库存明细报表\n");
        printf("  4. 药品消耗量分析报表\n");
        printf("  5. 药品出入库流水报表\n");
        printf("  0. 返回上一级\n");
        printf("=====================================================\n");
        printf("请选择：");
        choice = putin_int_retry();
        switch (choice) {
            case 1: showHospitalReport(sys); break;
            case 2: showDepartmentReport(sys); break;
            case 3: reportMedicineInventoryDetail(sys); break;
            case 4: reportMedicineConsumptionAnalysis(sys); break;
            case 5: reportMedicineFlowAnalysis(sys); break;
            case 0: return;
            default:
                printf("输入错误！\n");
                reportPause();
        }
    }
}