#include "common.h"
#include "admin.h"
#include "file.h"
#include "drug.h"
#include "patient_manager.h"
#include "doctor_manager.h"
#include "ward_manager.h"
#include "report.h"
#include "tool.h"

// ===================== 读取管理员 =====================
Admin *readAdmin() {
	FILE* fp = fopen("txt/admin.txt", "r");
	if (!fp) {
		printf("  【管理员】数据加载失败\n");
		return NULL;
	}

	Admin *head = NULL, *tail = NULL;
	char buf[512];
	fgets(buf, sizeof(buf), fp); // 跳过标题

	while (fgets(buf, sizeof(buf), fp)) {
		Admin* node = (Admin *)malloc(sizeof(Admin));
		if (!node) {
			printf("  【管理员】节点创建失败\n");
			continue;
		}

		int ret = sscanf(buf, "%d %s %s %s",
		                 &node->id, node->name, node->account, node->password);

		if (ret < 4) {
			free(node);
			continue;
		}
		node->next = NULL;

		if (!head)
			head = node;
		else
			tail->next = node;
		tail = node;
	}
	fclose(fp);
	printf("  【管理员】数据加载完成\n");
	return head;
}

// ===================== 管理员登录 =====================
Admin *adminLogin(Admin *admin_head) {
	if (!admin_head) {
		printf("暂无管理员数据！\n");
		return NULL;
	}

	char acc[30], pwd[30];
	printf("\n===== 管理员登录 =====\n");
	printf("账号：");
	scanf("%29s", acc);
	printf("密码：");
	scanf("%29s", pwd);

	Admin* p = admin_head;
	while (p) {
		if (strcmp(p->account, acc) == 0 && strcmp(p->password, pwd) == 0) {
			printf(" 登录成功！欢迎 %s\n", p->name);
			system("pause");
			return p;
		}
		p = p->next;
	}
	printf(" 账号或密码错误\n");
	system("pause");
	return NULL;
}

// ===================== 管理员菜单 =====================
// ===================== 管理员菜单 =====================
void adminMenu(Admin *self,
               Department *dept_head,
               Doctor *doc_head,
               Patients *pat_head,
               MedicalStaff *staff_head,
               Ward *ward_head,
               Bed *bed_head,
               Medicine *med_head,

               AppSystem *sys) {
	if (!self)
		return;
	int choice, subChoice;

	while (1) {
		system("cls");
		printf("=========================================================\n");
	    printf("|| %-51s ||\n", "                  管 理 系 统");
	    printf("||=====================================================||\n");
	    printf("||  当前管理员：%-38s ||\n", self->name);
	    printf("||=====================================================||\n");
	    printf("||  1. 查看所有科室                                    ||\n");
	    printf("||  2. 医生管理中心                                    ||\n");
	    printf("||  3. 患者 & 诊疗记录管理                             ||\n");
	    printf("||  4. 查看医务人员                                    ||\n");
	    printf("||  5. 数据分析                                        ||\n");
	    printf("||  6. 智能预测                                        ||\n");
	    printf("||  7. 病房管理                                        ||\n");
	    printf("||  8. 药房管理                                        ||\n");
	    printf("||  9. 系统配置                                        ||\n");
	    printf("||-----------------------------------------------------||\n");
	    printf("||  0. 退出登录                                        ||\n");
	    printf("=========================================================\n");
		printf("请选择：");
		choice = putin_int_retry();

		switch (choice) {
			case 1:
				system("cls");
				adminShowDept(dept_head);
				break;
			case 2:
				system("cls");
				adminDoctorManager(sys, dept_head);
				break;
			case 3:
				system("cls");
				adminPatientManager(sys, dept_head);
				break;
			case 4:
				system("cls");
				adminShowStaff(sys->staff_head, dept_head);
				break;
			case 5:
				system("cls");
				adminReportMenu(sys);
				break;
			case 6:
				system("cls");
				adminPredictionMenu(sys);
				break;
			case 7:
				system("cls");
				adminWardManager(sys, dept_head);
				break;
			// 原 case7 查看药品已删除

			case 8:
				while (1) {
					system("cls");
					printf("====================================================\n");
    				printf("||                药 房 管 理                     ||\n");
    				printf("||================================================||\n");
				    printf("||  1. 药品出入库管理（含时间查询）               ||\n");
				    printf("||  2. 药品信息增删改                             ||\n");
				    printf("||  3. 查看发药信息                               ||\n");
				    printf("||  4. 多维度查询药品（含查看全部）               ||\n");
				    printf("||  5. 药品库存预警                               ||\n");
				    printf("||------------------------------------------------||\n");
				    printf("||  0. 返回上一级                                 ||\n");
				    printf("====================================================\n");
    				printf(" 请选择功能：");
					subChoice = putin_int_retry();

					switch (subChoice) {
						case 1:
							medicineStockManager(sys, self);
							break;
						case 2:
							medicineEditManager(sys);
							break;
						case 3:
							medicineShowAllOrders(sys);
							break;
						case 4:
							medicineSearchMulti(sys);
							break;
						case 5:
							showMedicineWarning(sys);
							break;
						case 0:
							saveAllDrugData(sys); 
							goto EXIT_PHARMACY;
						default:
							printf("输入错误！\n");
							system("pause");
					}
				}
EXIT_PHARMACY:
				break;

			case 9:
				system("cls");
				printf("===============================\n");
				printf("        系统配置\n");
				printf("===============================\n");
				printf(" 1. 修改最大预约天数\n");
				printf(" 2. 修改药品预警阈值\n");
				printf(" 0. 返回\n");
				printf("请选择：");
				subChoice = putin_int_retry();
				if (subChoice == 1)
					setMaxAppointDays();
				if (subChoice == 2)
					setMedicineWarningThreshold(sys); // 已补 sys
				break;

			case 0:
				printf("已退出登录！\n");
				return;

			default:
				printf("输入错误！\n");
				system("pause");
		}
	}
}

// 查看系统中所有就诊记录（全局遍历，无权限过滤）
void showAllConsultations() {
	system("cls");
	printf("=====================================================\n");
	printf("                  系统所有就诊记录\n");
	printf("=====================================================\n");
	printf("就诊ID | 挂号ID | 患者ID | 医生ID | 医生姓名 | 科室ID | 就诊时间       | 症状         | 诊断           | 医嘱         | 是否检查 | 检查项目 | 检查结果 | 状态\n");
	printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");

	// 访问全局系统结构体
	extern AppSystem sys;
	Consultation *c = sys.consult_head;
	int count = 0;

	// 遍历所有就诊记录
	while (c != NULL) {
		count++;
		// 格式化输出所有字段（对齐更清晰）
		printf("%-6d | %-6d | %-6d | %-6d | %-8s | %-6d | %-14s | %-12s | %-14s | %-10s | %-6d | %-8s | %-8s | %-d\n",
		       c->consult_id,
		       c->reg_id,
		       c->patient_id,
		       c->doctor_id,
		       c->doctor_name,
		       c->dept_id,
		       c->consult_time,
		       c->symptom,
		       c->diagnosis,
		       c->advice,
		       c->need_check,
		       c->check_item,
		       c->check_result,
		       c->status);

		c = c->next_global; // 遍历下一条
	}

	// 统计结果
	if (count == 0) {
		printf("\n 系统中无任何就诊记录！\n");
	} else {
		printf("\n 共查询到 %d 条就诊记录\n", count);
	}
	printf("=====================================================\n");
	system("pause");
}

void adminShowAllMedicine(AppSystem *sys) {
	system("cls");
	printf("===================================================================================================================================================\n");
	printf("                                                                      药品总览（管理员）\n");
	printf("===================================================================================================================================================\n");
	printf("药品ID   通用名称               商品名称       规格           单位   售价     库存   阈值   科室   处方药   状态\n");
	printf("---------------------------------------------------------------------------------------------------------------------------------------------------\n");

	Medicine *m = sys->med_head;
	int count = 0;

	while (m) {
		count++;
		char pres_str[10];
		if (m->is_prescription == 1)
			strcpy(pres_str, "是");
		else
			strcpy(pres_str, "否");

		char status_str[15];
		if (m->status == 0)
			strcpy(status_str, "正常");
		else
			strcpy(status_str, "库存不足");

		printf("%-8d %-20s %-12s %-12s %-6s %-8.2f %-6d %-6d %-6d %-8s %s\n",
		       m->med_id,
		       m->common_name,
		       m->trade_name,
		       m->spec,
		       m->unit,
		       m->sell_price,
		       m->stock,
		       m->threshold,
		       m->dept_id,
		       pres_str,
		       status_str
		      );

		m = m->next;
	}

	if (count == 0) {
		printf("                                                      暂无药品数据！\n");
	}

	printf("===================================================================================================================================================\n");
	system("pause");
}

// 查看所有科室
void adminShowDept(Department *dept_head) {
	printf("\n----- 科室列表 -----\n");
	Department* d = dept_head;
	while (d) {
		printf("ID:%d  科室:%s\n", d->dept_id, d->dept_name);
		d = d->next;
	}
	system("pause");
}



// 查看所有医务人员
void adminShowStaff(MedicalStaff *staff_head, Department *dept_head) {
	printf("\n----- 医务人员 -----\n");
	MedicalStaff* s = staff_head;
	while (s) {
		char dept_name[30] = "未知科室";
		Department* d = dept_head;
		while (d) {
			if (d->dept_id == s->dept_id) {
				strcpy(dept_name, d->dept_name);
				break;
			}
			d = d->next;
		}
		printf("ID:%d  姓名:%s  科室:%s\n", s->id, s->name, dept_name);
		s = s->next;
	}
	system("pause");
}


// 查看所有药品
void adminShowMedicine(Medicine *med_head) {
	system("cls");
	printf("========================================================================================================================\n");
	printf("                                                      药品总览\n");
	printf("========================================================================================================================\n");
	printf("药品ID   通用名             规格        单位   售价     库存   科室   处方药   状态\n");
	printf("------------------------------------------------------------------------------------------------------------------------\n");
	Medicine* m = med_head;
	int cnt = 0;
	while (m) {
		cnt++;
		char pres[10];
		if (m->is_prescription == 1)
			strcpy(pres, "是");
		else
			strcpy(pres, "否");

		char stat[12];
		if (m->status == 0)
			strcpy(stat, "正常");
		else
			strcpy(stat, "库存不足");

		printf("%-8d %-18s %-10s %-6s %-8.2f %-6d %-6d %-8s %s\n",
		       m->med_id, m->common_name, m->spec, m->unit,
		       m->sell_price, m->stock, m->dept_id, pres, stat);
		m = m->next;
	}
	if (cnt == 0)
		printf("                                              暂无药品数据！\n");
	system("pause");
}


// 保存系统配置到文件
void saveSysConfig();

// ===================== 设置药品预警阈值（全局+批量药品+保存配置）=====================
void setMedicineWarningThreshold(AppSystem *sys) {
	// 全局系统预警阈值
	extern int MEDICINE_WARNING_THRESHOLD;

	system("cls");
	printf("=============================================\n");
	printf("      设置药品预警阈值（全局+全部药品）\n");
	printf("=============================================\n");
	printf("当前全局阈值：%d\n", MEDICINE_WARNING_THRESHOLD);
	printf("=============================================\n");

	int new_val;
	printf("请输入新的预警阈值：");
	new_val = putin_int_retry();

	if (new_val <= 0) {
		printf(" 阈值必须大于 0！\n");
		system("pause");
		return;
	}

	// 1. 更新全局变量
	MEDICINE_WARNING_THRESHOLD = new_val;

	// 2. 遍历所有药品，批量更新每个药品的阈值
	Medicine *m = sys->med_head;
	int count = 0;
	while (m) {
		m->threshold = new_val;
		m->status = (m->stock < m->threshold) ? 1 : 0;
		count++;
		m = m->next;
	}

	// 3. ? 保存系统配置到文件（你要的这句！我加上了！）
	saveSysConfig();

	// 提示成功
	printf(" 设置成功！\n");
	printf(" 全局系统阈值已更新：%d\n", new_val);
	printf(" 已同步更新 %d 个药品的预警阈值\n", count);
	printf(" 系统配置已保存到文件！\n");

	system("pause");
}

// 修改最大预约天数
void setMaxAppointDays() {
	extern int MAX_APPOINT_DAYS;
	printf("当前可预约天数：%d\n", MAX_APPOINT_DAYS);
	printf("输入新天数（1-7）：");

	int new_day;
	new_day = putin_int_retry();

	if (new_day >= 1 && new_day <= 7) {
		MAX_APPOINT_DAYS = new_day;
		saveSysConfig();  // 保存到文件 ?
		printf(" 设置成功！\n");
	} else {
		printf(" 请输入1~7！\n");
	}
	system("pause");
}


static int parseDatePart(const char *time, int *year, int *month, int *day) {
	if (!time || sscanf(time, "%d-%d-%d", year, month, day) != 3)
		return 0;
	if (*year <= 0 || *month <= 0 || *day <= 0)
		return 0;
	return 1;
}

static int dateToSerial(int year, int month, int day) {
	int total = year * 365 + day;
	int m;
	static int mdays[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	for (m = 1; m < month && m <= 12; m++)
		total += mdays[m];
	total += year / 4 - year / 100 + year / 400;
	if (month <= 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
		total--;
	return total;
}

static int getDateSerial(const char *time) {
	int year, month, day;
	if (!parseDatePart(time, &year, &month, &day))
		return 0;
	return dateToSerial(year, month, day);
}

static const char *findDeptName(AppSystem *sys, int dept_id) {
	Department *dept = sys->dept_head;
	while (dept) {
		if (dept->dept_id == dept_id)
			return dept->dept_name;
		dept = dept->next;
	}
	return "未知科室";
}

static int countDeptDoctors(AppSystem *sys, int dept_id) {
	int count = 0;
	Doctor *doc = sys->doc_head;
	while (doc) {
		if (doc->dept_id == dept_id && doc->state == 1)
			count++;
		doc = doc->next;
	}
	return count;
}


static int countDeptDoctorCapacity(AppSystem *sys, int dept_id) {
	int capacity = 0;
	Doctor *doc = sys ? sys->doc_head : NULL;
	while (doc) {
		if (doc->dept_id == dept_id && doc->state == 1) {
			capacity += doc->max_accept > 0 ? doc->max_accept : 16;
		}
		doc = doc->next;
	}
	return capacity;
}

static const char *demoPressureLevel(double rate) {
	if (rate >= 100.0)
		return "高压";
	if (rate >= 80.0)
		return "偏高";
	if (rate >= 50.0)
		return "正常";
	return "宽松";
}

static int countDeptBeds(AppSystem *sys, int dept_id) {
	int total = 0;
	Ward *ward = sys->ward_head;
	while (ward) {
		if (ward->dept_id == dept_id)
			total += ward->total_bed;
		ward = ward->next;
	}
	return total;
}

static int countDeptUsedBeds(AppSystem *sys, int dept_id) {
	int used = 0;
	Bed *bed = sys->bed_head;
	while (bed) {
		Ward *ward = sys->ward_head;
		while (ward && ward->ward_id != bed->ward_id)
			ward = ward->next;
		if (ward && ward->dept_id == dept_id && bed->status == 2)
			used++;
		bed = bed->next;
	}
	return used;
}

static int getLatestHospitalDay(AppSystem *sys) {
	int latest = 0;
	Hospitalization *hosp = sys->hosp_head;
	while (hosp) {
		int in_day = getDateSerial(hosp->in_time);
		int out_day = getDateSerial(hosp->out_time);
		if (in_day > latest)
			latest = in_day;
		if (out_day > latest)
			latest = out_day;
		hosp = hosp->next_global;
	}
	return latest;
}

static int getLatestConsultDay(AppSystem *sys) {
	int latest = 0;
	Consultation *con = sys->consult_head;
	while (con) {
		int day = getDateSerial(con->consult_time);
		if (day > latest)
			latest = day;
		con = con->next_global;
	}
	return latest;
}

void predictBedDemand(AppSystem *sys) {
	Department *dept;
	int latest_day;
	system("cls");
	printf("===============================================================\n");
	printf("                    床位资源预测分析\n");
	printf("===============================================================\n");
	if (!sys || !sys->hosp_head) {
		printf("暂无住院历史数据，无法预测床位需求。\n");
		system("pause");
		return;
	}

	latest_day = getLatestHospitalDay(sys);
	printf("预测口径：基于最近30天住院记录，预测未来7天短期床位需求。\n");
	printf("科室ID 科室名称       床位数 当前占用 近7日入院 近30日入院 平均住院天数 预测需求 建议\n");
	printf("--------------------------------------------------------------------------------\n");

	dept = sys->dept_head;
	while (dept) {
		int admissions7 = 0, admissions30 = 0, stay_count = 0;
		int total_stay = 0, total_beds, current_used, predicted, shortage;
		double avg_stay, daily_admit, demand;
		Hospitalization *hosp = sys->hosp_head;

		while (hosp) {
			if (hosp->dept_id == dept->dept_id) {
				int in_day = getDateSerial(hosp->in_time);
				int out_day = getDateSerial(hosp->out_time);
				if (in_day > 0 && latest_day - in_day < 7)
					admissions7++;
				if (in_day > 0 && latest_day - in_day < 30)
					admissions30++;
				if (in_day > 0) {
					int stay;
					if (out_day <= 0 || out_day < in_day)
						out_day = latest_day + 1;
					stay = out_day - in_day;
					if (stay < 1)
						stay = 1;
					total_stay += stay;
					stay_count++;
				}
			}
			hosp = hosp->next_global;
		}

		total_beds = countDeptBeds(sys, dept->dept_id);
		current_used = countDeptUsedBeds(sys, dept->dept_id);
		avg_stay = (stay_count > 0) ? (double)total_stay / stay_count : 0.0;
		daily_admit = (admissions30 > 0) ? (double)admissions30 / 30.0 : (double)admissions7 / 7.0;
		demand = current_used + daily_admit * 7.0 * (avg_stay > 0 ? avg_stay / 7.0 : 1.0);
		predicted = (int)(demand + 0.999);
		shortage = predicted - total_beds;

		printf("%-6d %-14s %-6d %-8d %-8d %-10d %-12.1f %-8d ",
		       dept->dept_id, dept->dept_name, total_beds, current_used,
		       admissions7, admissions30, avg_stay, predicted);
		if (total_beds == 0)
			printf("建议建立病房或临时借床\n");
		else if (shortage > 0)
			printf("预计缺口%d张，建议跨科调配/加床\n", shortage);
		else if (total_beds - predicted >= 3)
			printf("预计富余%d张，可支援高压科室\n", total_beds - predicted);
		else
			printf("床位基本匹配，保持观察\n");

		dept = dept->next;
	}
	system("pause");
}

void predictDoctorWorkload(AppSystem *sys) {
	Department *dept;
	int latest_day;
	system("cls");
	printf("===============================================================\n");
	printf("                  医生工作安排预测分析\n");
	printf("===============================================================\n");
	if (!sys || !sys->consult_head) {
		printf("暂无诊疗历史记录，无法预测医生工作负荷。\n");
		system("pause");
		return;
	}

	latest_day = getLatestConsultDay(sys);
	printf("预测口径：基于最近7天/30天诊疗记录，并结合医生状态和日接诊上限估算未来7天压力。\n");
	printf("科室ID 科室名称       医生数 日容量 近7日 近30日 日均量 压力指数 未来7天 建议\n");
	printf("--------------------------------------------------------------------------------\n");

	dept = sys->dept_head;
	while (dept) {
		int consult7 = 0, consult30 = 0;
		int doctors = countDeptDoctors(sys, dept->dept_id);
		int capacity = countDeptDoctorCapacity(sys, dept->dept_id);
		double daily, pressure;
		int future7, need_doctors;
		Consultation *con = sys->consult_head;

		while (con) {
			if (con->dept_id == dept->dept_id) {
				int day = getDateSerial(con->consult_time);
				if (day > 0 && latest_day - day < 7)
					consult7++;
				if (day > 0 && latest_day - day < 30)
					consult30++;
			}
			con = con->next_global;
		}

		if (consult7 > 0) {
			daily = (double)consult7 / 7.0;
		} else if (consult30 > 0) {
			daily = (double)consult30 / 30.0;
		} else {
			daily = 0.0;
		}

		// 2. 预测未来7天总量
		future7 = (int)(daily * 7.0 + 0.999); // +0.999 是为了向上取整

		// 3. 计算压力指数 (百分比)
		// 逻辑：(日均接诊量 / 科室日总容量) * 100%
		pressure = capacity > 0 ? (daily * 100.0 / capacity) : (daily > 0 ? 100.0 : 0.0);
		
		
		need_doctors = (int)(daily / 16.0 + 0.999);
		if (need_doctors < 1 && daily > 0)
			need_doctors = 1;

		printf("%-6d %-14s %-6d %-6d %-6d %-8d %-6.1f %-8.1f%% %-7d ",
		       dept->dept_id, dept->dept_name, doctors, capacity, consult7, consult30,
		       daily, pressure, future7);
		if (doctors == 0 && future7 > 0)
			printf("[%s] 无可用医生，建议立即增配\n", demoPressureLevel(pressure));
		else if (pressure >= 100.0 || need_doctors > doctors)
			printf("[%s] 超出接诊能力，建议增配%d名医生或限号\n", demoPressureLevel(pressure),
			       need_doctors - doctors > 0 ? need_doctors - doctors : 1);
		else if (pressure >= 80.0)
			printf("[%s] 接近满负荷，建议增加排班弹性\n", demoPressureLevel(pressure));
		else if (pressure < 40.0 && doctors > 1)
			printf("[%s] 资源较宽松，可支援高压科室\n", demoPressureLevel(pressure));
		else
			printf("[%s] 配置基本合理，按趋势排班\n", demoPressureLevel(pressure));

		dept = dept->next;
	}
	system("pause");
}

void adminPredictionMenu(AppSystem *sys) {
	int choice;
	while (1) {
		system("cls");
		printf("===============================\n");
		printf("        智能预测\n");
		printf("===============================\n");
		printf(" 1. 床位资源预测\n");
		printf(" 2. 医生工作安排预测\n");
		printf(" 0. 返回上一级\n");
		printf("请选择：");
		choice = putin_int_retry();
		switch (choice) {
			case 1:
				predictBedDemand(sys);
				break;
			case 2:
				predictDoctorWorkload(sys);
				break;
			case 0:
				return;
			default:
				printf("输入错误！\n");
				system("pause");
		}
	}
}


