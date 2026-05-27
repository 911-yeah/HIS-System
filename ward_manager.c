#include "ward_manager.h"
#include "common.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "tool.h"
#include "room.h"
#include "department.h"

void findPatientByBedNo(AppSystem *sys) {
	char target_bed_no[20];
	Bed *current_bed = sys->bed_head;
	int found_bed = 0;

	printf("\n-----------------------------------------------------\n");
	printf("请输入要查询的【床位显示编号】(例如 101-1): ");
	scanf("%s", target_bed_no);

	// 1. 遍历床位链表，寻找匹配的床位号
	while (current_bed != NULL) {
		if (strcmp(current_bed->bed_no, target_bed_no) == 0) {
			found_bed = 1;
			break; // 找到了目标床位，跳出循环
		}
		current_bed = current_bed->next;
	}

	if (!found_bed) {
		printf("系统中不存在床位 [%s]。\n", target_bed_no);
		system("pause");
		return;
	}

	// --- 找到床位后，开始判断状态 ---

	// 如果床位是空闲的 (status == 1)
	if (current_bed->status == 1) {
		printf("-----------------------------------------------------\n");
		printf("床位 [%s] 当前状态：空闲\n", current_bed->bed_no);
		printf("没有患者居住。\n");
		printf("-----------------------------------------------------\n");
	}
	// 如果床位是待清理 (status == 3)
	else if (current_bed->status == 3) {
		printf("-----------------------------------------------------\n");
		printf("床位 [%s] 当前状态：待清理\n", current_bed->bed_no);
		printf("暂无患者居住。\n");
		printf("-----------------------------------------------------\n");
	}
	// 如果床位已占用 (status == 2)，则去查患者信息
	else if (current_bed->status == 2) {
		Patients *current_pat = sys->pat_head;
		int patient_found = 0;

		// 2. 拿着 bed->patient_id 去患者链表里找人
		while (current_pat != NULL) {
			// 假设 Patients 结构体中有 id 字段
			if (current_pat->id == current_bed->patient_id) {
				patient_found = 1;

				printf("\n=====================================================\n");
				printf("                    床位入住详情                     \n");
				printf("=====================================================\n");
				printf("  【床位信息】\n");
				printf("  床位编号 : %s\n", current_bed->bed_no);
				printf("  所属病房ID: %d\n", current_bed->ward_id);
				printf("  床位状态 : 已占用\n");
				printf("-----------------------------------------------------\n");
				printf("  【患者信息】\n");
				printf("  患者ID   : %d\n", current_pat->id);
				printf("  患者姓名 : %s\n", current_pat->name);
				// 如果您的 Patients 结构体还有其他信息（如性别、年龄），可以在这里打印
				// printf("  性别     : %s\n", current_pat->gender);
				// printf("  年龄     : %d\n", current_pat->age);
				printf("=====================================================\n");

				break; // 找到患者后退出循环
			}
			current_pat = current_pat->next;
		}

		if (!patient_found) {
			// 这种情况属于数据不一致：床位显示占用，但找不到对应患者记录
			printf("警告：床位 [%s] 显示为占用状态 (ID: %d)，\n", current_bed->bed_no, current_bed->patient_id);
			printf("但在患者档案中未找到该患者信息！\n");
		}
	}

	system("pause");
}

void findPatientBed(Bed *bed_head) {
	int search_id;
	Bed *current = bed_head;
	int found = 0;

	printf("\n-----------------------------------------------------\n");
	printf("请输入要查找的【患者ID】: ");

	// 简单的输入检查，防止非数字输入导致死循环
	if (scanf("%d", &search_id) != 1) {
		printf("输入格式错误！\n");
		system("pause");
		return;
	}

	printf("正在查找患者 ID: %d ...\n", search_id);
	printf("-----------------------------------------------------\n");

	while (current != NULL) {
		// 判断条件：床位被占用(2) 且 绑定的患者ID匹配
		if (current->status == 2 && current->patient_id == search_id) {
			printf(">>> 找到床位信息 <<<\n");
			printf("  床位编号 : %d\n", current->bed_id);
			printf("  病房编号 : %d\n", current->ward_id);
			printf("  床位显示号: %s\n", current->bed_no);
			printf("  当前状态 : 已占用\n");
			printf("  绑定患者ID: %d\n", current->patient_id);
			printf("-----------------------------------------------------\n");
			found = 1;

			// 如果一个患者只能住一个床位，找到后可以直接 break
			// 如果需要查找该患者在所有历史或不同病区的床位，可以去掉 break
			break;
		}
		current = current->next;
	}

	if (!found) {
		printf("未找到患者 ID [%d] 的住院床位记录。\n", search_id);
		printf("(提示：患者可能未入院，或床位状态不是'已占用')\n");
		printf("-----------------------------------------------------\n");
	}
	system("pause");
}

const char *getWardTypeName(int type) {
	switch (type) {
		case 1:
			return "普通病房";
		case 2:
			return "ICU病房";
		case 3:
			return "VIP病房";
		case 4:
			return "隔离病房";
		default:
			return "未知类型";
	}
}

// 辅助函数：护理等级名称转换
const char *getCareLevelName(int care_level) {
	switch (care_level) {
		case 1:
			return "特级护理";
		case 2:
			return "一级护理";
		case 3:
			return "二级护理";
		case 4:
			return "三级护理";
		default:
			return "无护理";
	}
}

// 辅助函数：房间类型名称转换
const char *getRoomTypeName(int room_type) {
	switch (room_type) {
		case 1:
			return "单人间";
		case 2:
			return "双人间";
		case 3:
			return "三人间";
		case 4:
			return "四人间";
		default:
			return "未知类型";
	}
}

// ===================== 病房管理主菜单 =====================
void adminWardManager(AppSystem *sys, Department *dept_head) {
	if (!sys)
		return;

	int choice;
	while (1) {
		system("cls");
		printf("=====================================================\n");
		printf("                    病房管理中心                     \n");
		printf("=====================================================\n");
		printf("  1. 病房管理\n");
		printf("  2. 查看床位\n");
		printf("-----------------------------------------------------\n");
		printf("  0. 返回上一级\n");
		printf("=====================================================\n");
		printf("请选择：");
		choice = putin_int_retry();

		switch (choice) {
			case 1:
				while (1) {
					int wardChoice;
					system("cls");
					printf("=====================================================\n");
					printf("                      病房管理                       \n");
					printf("=====================================================\n");
					printf("  1. 查看所有病房\n");
					printf("  2. 新增病房\n");
					printf("  3. 编辑病房床位数\n");
					printf("  4. 删除病房\n");
					printf("-----------------------------------------------------\n");
					printf("  0. 返回上一级\n");
					printf("=====================================================\n");
					printf("请选择：");
					wardChoice = putin_int_retry();

					switch (wardChoice) {
						case 1:
							adminShowWard(sys->ward_head, dept_head);
							break;
						case 2:
							adminAddWard(sys);
//                    bindWardToDept(sys->dept_head, sys->ward_head);
							saveWard(sys->ward_head);
							break;
						case 3:
							adminEditWard(sys);
//                    bindWardToDept(sys->dept_head, sys->ward_head);
							saveWard(sys->ward_head);
							break;
						case 4:
							adminDeleteWard(sys);
//                    bindWardToDept(sys->dept_head, sys->ward_head);
							saveWard(sys->ward_head);
							break;
						case 0:
							goto back_to_ward_main;
						default:
							printf("输入错误！\n");
							system("pause");
					}
				}
back_to_ward_main:
				break;

			case 2:
				while (1) {
					int bedChoice;
					system("cls");
					printf("=====================================================\n");
					printf("                      查看床位                       \n");
					printf("=====================================================\n");
					printf("  1. 床位列表\n");
					printf("  2. 查找患者\n");
					printf("  3. 查看床位\n");
//                printf("  4. 删除床位\n");
					printf("-----------------------------------------------------\n");
					printf("  0. 返回上一级\n");
					printf("=====================================================\n");
					printf("请选择：");
					bedChoice = putin_int_retry();

					switch (bedChoice) {
						case 1:
							adminShowBed(sys->bed_head);
							break;
						case 2:
							findPatientBed(sys->bed_head);
							break;
						case 3:
							findPatientByBedNo(sys);
							break;
//                case 4:
//                    adminDeleteBed(sys);
//                    bindBedToWard(sys->ward_head, sys->bed_head);
//                    saveBed(sys->bed_head);
//                    break;
						case 0:
							goto back_to_ward_main;
						default:
							printf("输入错误！\n");
							system("pause");
					}
				}

			case 0:
				return;
			default:
				printf("输入错误！\n");
				system("pause");
		}
	}
}


void adminAddWard(AppSystem *sys) {
	system("cls");
	printf("===== 新增病房 =====\n");

	Ward *w = (Ward *)malloc(sizeof(Ward));
	if (!w) {
		printf("内存分配失败！\n");
		system("pause");
		return;
	}
	memset(w, 0, sizeof(Ward));

	// ==================== 1. 录入基本信息 ====================
	printf("输入病房ID：");
	w->ward_id = putin_int_retry();

	printf("\n【科室对照表】\n");
	printf("1-内科  2-外科  3-妇产科  4-儿科  5-骨科\n");
	printf("6-眼科  7-耳鼻喉科  8-皮肤科  9-口腔科  10-精神科\n");
	printf("11-传染科  12-康复科  13-急诊科  14-检验科  15-影像科\n");
	printf("请输入所属科室ID（1~15）：");
	w->dept_id = putin_int_retry();

	printf("输入病房名称（最多29个字符）：");
	scanf("%29s", w->ward_name);
	while (getchar() != '\n');

	// ==================== 2. 选择配置 ====================
	printf("\n选择病房类型：\n  1-普通  2-ICU  3-VIP  4-隔离\n请选择(1-4)：");
	do {
		w->type = putin_int_retry();
	} while (w->type < 1 || w->type > 4);

	printf("\n选择护理等级：\n  1-特级  2-一级  3-二级  4-三级\n请选择(1-4)：");
	do {
		w->care_level = putin_int_retry();
	} while (w->care_level < 1 || w->care_level > 4);

	printf("\n选择房间类型（决定床位数量）：\n  1-单人间(1床)  2-双人间(2床)  3-三人间(3床)  4-四人间(4床)\n请选择(1-4)：");
	do {
		w->room_type = putin_int_retry();
	} while (w->room_type < 1 || w->room_type > 4);

	// ==================== 3. 确定床位数 ====================
	int bed_counts[] = {0, 1, 2, 3, 4};
	w->total_bed = bed_counts[w->room_type];
	printf(">> 系统已设定总床位数为：%d\n", w->total_bed);

	// ==================== 4. 【核心】自动生成床位数据 ====================
	w->bed_list = NULL; // 初始化该病房的床位链表头

	// 计算下一个可用的全局床位ID (遍历全局链表找最大值)
	int next_global_bed_id = 1;
	Bed* temp_bed = sys->bed_head;
	while (temp_bed) {
		if (temp_bed->bed_id >= next_global_bed_id) {
			next_global_bed_id = temp_bed->bed_id + 1;
		}
		temp_bed = temp_bed->next;
	}

	printf(">> 正在生成 %d 张床位...\n", w->total_bed);
    int i;
	for (i = 1; i <= w->total_bed; i++) {
		// 1. 创建新床位节点
		Bed* new_bed = (Bed *)malloc(sizeof(Bed));
		if (!new_bed) {
			printf("床位内存分配失败！\n");
			continue;
		}
		memset(new_bed, 0, sizeof(Bed));

		// 2. 赋值
		new_bed->bed_id = next_global_bed_id++; // 使用计算好的唯一ID
		new_bed->ward_id = w->ward_id;          // 绑定病房ID

		// 格式化床位号：例如病房ID是101，则生成 101-1, 101-2
		char prefix[10];
		sprintf(prefix, "%d", w->ward_id);
		sprintf(new_bed->bed_no, "%s-%d", prefix, i);

		new_bed->status = 1;      // 默认空闲
		new_bed->patient_id = 0;  // 默认无患者
		new_bed->next = NULL;     // 全局链表指针置空
		new_bed->next_ward = NULL;// 病房内链表指针置空

		// 3. 插入到【全局床位链表】 (头插法，简单快速)
		new_bed->next = sys->bed_head;
		sys->bed_head = new_bed;

		// 4. 插入到【当前病房的床位链表】 (尾插法，保持1,2,3顺序)
		if (w->bed_list == NULL) {
			w->bed_list = new_bed;
		} else {
			Bed* tail = w->bed_list;
			while (tail->next_ward != NULL) {
				tail = tail->next_ward;
			}
			tail->next_ward = new_bed;
		}
	}
	printf(">> 床位生成完毕并已加入系统。\n\n");

	// ==================== 5. 录入价格和占用情况 ====================
	printf("输入已用床位数（0-%d）：", w->total_bed);
	do {
		w->used_bed = putin_int_retry();
		if (w->used_bed < 0 || w->used_bed > w->total_bed) {
			printf("无效输入！请输入0-%d之间的数字：", w->total_bed);
		}
	} while (w->used_bed < 0 || w->used_bed > w->total_bed);

	printf("输入床位单价（元/天）：");
	w->bed_price = putin_float_retry();
	if (w->bed_price < 0)
		w->bed_price = 0.0;

	// ==================== 6. 将病房加入系统链表 ====================
	w->next = sys->ward_head;
	w->next_dept = NULL; // 如果有科室内部链表逻辑，这里可能需要处理
	sys->ward_head = w;

	// ==================== 7. 显示结果 ====================
	const char* dept_names[] = {"", "内科", "外科", "妇产科", "儿科", "骨科", "眼科", "耳鼻喉科", "皮肤科", "口腔科", "精神科", "传染科", "康复科", "急诊科", "检验科", "影像科"};
	const char* type_str[] = {"", "普通病房", "ICU病房", "VIP病房", "隔离病房"};
	const char* care_str[] = {"", "特级护理", "一级护理", "二级护理", "三级护理"};
	const char* room_str[] = {"", "单人间", "双人间", "三人间", "四人间"};

	printf("\n================ 新增成功 ================\n");
	printf("病房：%s (ID:%d) | 科室：%s\n", w->ward_name, w->ward_id,
	       (w->dept_id >= 1 && w->dept_id <= 15) ? dept_names[w->dept_id] : "未知");
	printf("类型：%s | 房型：%s | 价格：%.2f元\n", type_str[w->type], room_str[w->room_type], w->bed_price);
	printf("床位统计：共%d张, 初始占用%d张\n", w->total_bed, w->used_bed);

	printf("已生成床位编号: ");
	Bed* b = w->bed_list;
	while (b) {
		printf("[%s(ID:%d)] ", b->bed_no, b->bed_id);
		b = b->next_ward;
	}
	printf("\n==========================================\n");

	system("pause");
}


// 辅助函数：读取一行，若为空则返回 0，否则将内容复制到 buffer
int get_line_or_empty(char *buffer, int size) {
	if (!fgets(buffer, size, stdin)) {
		buffer[0] = '\0';
		return 0;
	}
	// 去除末尾换行符
	int len = strlen(buffer);
	if (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
		buffer[len - 1] = '\0';
		if (len > 1 && buffer[len - 2] == '\r')
			buffer[len - 2] = '\0';
	}
	return strlen(buffer) > 0;
}

void adminEditWard(AppSystem *sys) {
	system("cls");
	printf("===== 修改病房床位数 =====\n");

	int id;
	printf("请输入要修改的病房ID：");
	id = putin_int_retry();

	Ward *w = sys->ward_head;
	while (w) {
		if (w->ward_id == id) {
			// --- 显示当前信息 ---
			const char* type_str[] = {"", "普通病房", "ICU病房", "VIP病房", "隔离病房"};
			const char* care_str[] = {"", "特级护理", "一级护理", "二级护理", "三级护理"};
			const char* room_str[] = {"", "单人间", "双人间", "三人间", "四人间"};
			const char* dept_names[] = {
				"", "内科", "外科", "妇产科", "儿科", "骨科",
				"眼科", "耳鼻喉科", "皮肤科", "口腔科", "精神科",
				"传染科", "康复科", "急诊科", "检验科", "影像科"
			};

			printf("\n[当前信息]\n");
			printf("病房：%d - %s | 科室：%s\n", w->ward_id, w->ward_name,
			       (w->dept_id >= 1 && w->dept_id <= 15) ? dept_names[w->dept_id] : "未知");
			printf("房型：%s | 床位数：%d | 已用：%d\n", room_str[w->room_type], w->total_bed, w->used_bed);

			char input[100];
			int temp_int;
			float temp_float;
			int old_total_bed = w->total_bed; // 记录旧床位数

			printf("\n--- 修改配置 (回车保留原值) ---\n");

			// === 总床位数 ===
			do {
				printf("新总床位数 (当前 %d): ", w->total_bed);
				if (!get_line_or_empty(input, sizeof(input)))
					break;
				if (sscanf(input, "%d", &temp_int) == 1 && temp_int > 0) {
					w->total_bed = temp_int;
					break;
				}
				printf("输入无效！\n");
			} while (1);

			// === 已用床位数 ===
			do {
				printf("新已用床位数 (0~%d): ", w->total_bed);
				if (!get_line_or_empty(input, sizeof(input)))
					break;
				if (sscanf(input, "%d", &temp_int) == 1 && temp_int >= 0 && temp_int <= w->total_bed) {
					w->used_bed = temp_int;
					break;
				}
				printf("输入无效！\n");
			} while (1);

			// ==================== 【核心修改】床位置换逻辑 ====================
			if (w->total_bed != old_total_bed) {
				printf("\n>> 检测到床位数变更 (%d -> %d)，正在重置床位...", old_total_bed, w->total_bed);

				// --- 第一步：彻底清除旧床位 ---
				Bed* current_ward_bed = w->bed_list;
				while (current_ward_bed != NULL) {
					Bed* to_delete = current_ward_bed;
					current_ward_bed = current_ward_bed->next_ward; // 提前保存下一个节点

					// 在全局链表中查找并删除该节点
					Bed* global_curr = sys->bed_head;
					Bed* global_prev = NULL;

					while (global_curr != NULL) {
						if (global_curr->bed_id == to_delete->bed_id) {
							// 找到了，执行断链
							if (global_prev == NULL) {
								// 如果是头节点
								sys->bed_head = global_curr->next;
							} else {
								// 如果是中间或尾部节点
								global_prev->next = global_curr->next;
							}
							break; // 删除后跳出全局循环
						}
						global_prev = global_curr;
						global_curr = global_curr->next;
					}
					free(to_delete); // 释放内存
				}
				// 关键：清空病房内部的链表指针，防止残留
				w->bed_list = NULL;

				// --- 第二步：生成新床位 ---
				// 计算下一个可用的全局ID
				int next_global_bed_id = 1;
				Bed* temp_check = sys->bed_head;
				while (temp_check) {
					if (temp_check->bed_id >= next_global_bed_id) {
						next_global_bed_id = temp_check->bed_id + 1;
					}
					temp_check = temp_check->next;
				}
                int i;
				for ( i = 1; i <= w->total_bed; i++) {
					Bed* new_bed = (Bed *)malloc(sizeof(Bed));
					memset(new_bed, 0, sizeof(Bed));

					new_bed->bed_id = next_global_bed_id++;
					new_bed->ward_id = w->ward_id;
					sprintf(new_bed->bed_no, "%d-%d", w->ward_id, i);
					new_bed->status = 1;
					new_bed->patient_id = 0;
					new_bed->next_ward = NULL;

					// 加入全局链表
					new_bed->next = sys->bed_head;
					sys->bed_head = new_bed;

					// 加入病房内部链表 (尾插法)
					if (w->bed_list == NULL) {
						w->bed_list = new_bed;
					} else {
						Bed* tail = w->bed_list;
						while (tail->next_ward != NULL) {
							tail = tail->next_ward;
						}
						tail->next_ward = new_bed;
					}
				}
				printf("完成。\n");
			}
			// ==================================================================

			printf("\n[修改后信息]\n");
			printf("病房：%d - %s | 床位数：%d | 已用：%d\n", w->ward_id, w->ward_name, w->total_bed, w->used_bed);
			printf("\n病房信息及床位数据已更新！\n");
			system("pause");
			return;
		}
		w = w->next;
	}
	printf("\n未找到ID为 %d 的病房！\n", id);
	system("pause");
}

void adminDeleteWard(AppSystem *sys) {
	system("cls");
	printf("===== 删除病房 =====\n");

	int id;
	printf("请输入要删除的病房ID：");
	id = putin_int_retry();

	// 1. 查找病房
	Ward *w = sys->ward_head, *pre_ward = NULL;
	while (w) {
		if (w->ward_id == id) {
			// ==================== 显示确认信息 ====================
			const char* type_str[] = {"", "普通病房", "ICU病房", "VIP病房", "隔离病房"};
			const char* care_str[] = {"", "特级护理", "一级护理", "二级护理", "三级护理"};
			const char* room_str[] = {"", "单人间", "双人间", "三人间", "四人间"};
			const char* dept_names[] = {
				"", "内科", "外科", "妇产科", "儿科", "骨科",
				"眼科", "耳鼻喉科", "皮肤科", "口腔科", "精神科",
				"传染科", "康复科", "急诊科", "检验科", "影像科"
			};

			printf("\n找到以下病房\n");
			printf("病房编号：%d | 名称：%s | 科室：%s\n",
			       w->ward_id, w->ward_name,
			       (w->dept_id >= 1 && w->dept_id <= 15) ? dept_names[w->dept_id] : "未知科室");
			printf("类型：%s | 护理：%s | 房间：%s | 床位：%d/%d | 单价：%.2f元/天\n",
			       type_str[w->type],
			       care_str[w->care_level],
			       room_str[w->room_type],
			       w->used_bed, w->total_bed,
			       w->bed_price);

			// ==================== 确认删除 ====================
			printf("\n警告：此操作将永久删除该病房及其关联的 %d 张床位！\n", w->total_bed);
			printf("确定要删除吗？(y/n)：");
			char confirm = getchar();
			while (getchar() != '\n');

			if (confirm == 'y' || confirm == 'Y') {

				// ==================== 【核心】同步删除床位 ====================
				Bed* current_bed = w->bed_list; // 从病房的床位链表头开始
				while (current_bed != NULL) {
					Bed* to_delete = current_bed;
					current_bed = current_bed->next_ward; // 先保存下一个节点，防止断链

					// --- 步骤A: 从全局 sys->bed_head 链表中移除 ---
					Bed* global_b = sys->bed_head;
					Bed* global_pre = NULL;

					while (global_b) {
						if (global_b->bed_id == to_delete->bed_id) {
							// 找到了，断开连接
							if (global_pre == NULL) {
								sys->bed_head = global_b->next;
							} else {
								global_pre->next = global_b->next;
							}
							break; // 删除后跳出全局循环
						}
						global_pre = global_b;
						global_b = global_b->next;
					}

					// --- 步骤B: 释放内存 ---
					free(to_delete);
				}
				// 此时，该病房关联的所有床位已从全局链表摘除并释放内存

				// ==================== 删除病房本身 ====================
				if (pre_ward == NULL)
					sys->ward_head = w->next;
				else
					pre_ward->next = w->next;

				free(w);
				printf("\n病房及关联床位已成功删除！\n");
			} else {
				printf("\n删除已取消。\n");
			}

			system("pause");
			return;
		}
		pre_ward = w;
		w = w->next;
	}

	// 未找到
	printf("\n 未找到ID为 %d 的病房！\n", id);
	system("pause");
}

// ===================== 新增床位 =====================
void adminAddBed(AppSystem *sys) {
	system("cls");
	printf("===== 新增床位 =====\n");

	Bed *b = (Bed *)malloc(sizeof(Bed));
	memset(b, 0, sizeof(Bed));

	printf("输入床位ID：");
	b->bed_id = putin_int_retry();
	printf("输入所属病房ID：");
	b->ward_id = putin_int_retry();
	printf("输入床位编号(如101-1)：");
	scanf("%19s", b->bed_no);
	printf("输入状态(1空闲2占用3清理)：");
	b->status = putin_int_retry();
	printf("输入绑定患者ID(无则0)：");
	b->patient_id = putin_int_retry();

	b->next = sys->bed_head;
	sys->bed_head = b;

	printf("床位新增成功！\n");
	system("pause");
}

// ===================== 修改床位 =====================
void adminEditBed(AppSystem *sys) {
	int id;
	printf("输入要修改的床位ID：");
	id = putin_int_retry();

	Bed *b = sys->bed_head;
	while (b) {
		if (b->bed_id == id) {
			printf("输入新病房ID：");
			b->ward_id = putin_int_retry();
			printf("输入新床位编号：");
			scanf("%19s", b->bed_no);
			printf("输入新状态：");
			b->status = putin_int_retry();
			printf("输入新绑定患者ID(无则0)：");
			b->patient_id = putin_int_retry();

			printf("床位修改成功！\n");
			system("pause");
			return;
		}
		b = b->next;
	}
	printf("未找到床位！\n");
	system("pause");
}

// ===================== 删除床位 =====================
void adminDeleteBed(AppSystem *sys) {
	int id;
	printf("输入要删除的床位ID：");
	id = putin_int_retry();

	Bed *b = sys->bed_head, *pre = NULL;
	while (b) {
		if (b->bed_id == id) {
			if (pre == NULL)
				sys->bed_head = b->next;
			else
				pre->next = b->next;

			free(b);
			printf("删除成功！\n");
			system("pause");
			return;
		}
		pre = b;
		b = b->next;
	}
	printf("未找到床位！\n");
	system("pause");
}

// ===================== 统计指定病房的床位状态 =====================
static void demoCountWardBeds(Ward *ward, int *total, int *freeBeds, int *usedBeds, int *cleanBeds) {
	Bed *bed;
	*total = *freeBeds = *usedBeds = *cleanBeds = 0;
	if (!ward)
		return;
	bed = ward->bed_list;
	while (bed) {
		(*total)++;
		if (bed->status == 1)
			(*freeBeds)++;
		else if (bed->status == 2)
			(*usedBeds)++;
		else (*cleanBeds)++;
		bed = bed->next_ward;
	}
}

static const char *demoBedStatusName(int status) {
	if (status == 1)
		return "空闲";
	if (status == 2)
		return "已占用";
	return "待清理";
}

static void demoPrintBedAdvice(int total, int used, int clean) {
	double rate = total > 0 ? used * 100.0 / total : 0.0;
	printf("\n\n");
	printf("床位总数:%d  已占用:%d  待清理:%d  使用率:%.1f%%\n", total, used, clean, rate);
	if (total == 0) {
		printf("建议：当前没有床位数据，演示时可先新增床位。\n");
	} else if (rate >= 90.0) {
		printf("建议：床位压力高，建议临时加床或跨科调配。\n");
	} else if (rate >= 75.0) {
		printf("建议：床位接近饱和，建议提前关注入院安排。\n");
	} else if (clean > 0) {
		printf("建议：存在待清理床位，优先安排清洁以提高可用床位。\n");
	} else {
		printf("建议：床位资源相对充足，可支持正常入院安排。\n");
	}
}

// 查看所有床位
void adminShowBed(Bed *bed_head) {
	int total = 0, freeBeds = 0, usedBeds = 0, cleanBeds = 0;
	Bed* b = bed_head;
	system("cls");
	printf("==================== 床位资源看板 ====================\n");
	printf("%-8s %-8s %-12s %-10s %-10s\n", "床位ID", "病房ID", "床位号", "患者ID", "状态");
	printf("------------------------------------------------------\n");
	while (b) {
		total++;
		if (b->status == 1)
			freeBeds++;
		else if (b->status == 2)
			usedBeds++;
		else
			cleanBeds++;
		printf("%-8d %-8d %-12s %-10d %-10s\n", b->bed_id, b->ward_id, b->bed_no, b->patient_id, demoBedStatusName(b->status));
		b = b->next;
	}
	printf("------------------------------------------------------\n");
	printf("空闲:%d  占用:%d  待清理:%d\n", freeBeds, usedBeds, cleanBeds);
	demoPrintBedAdvice(total, usedBeds, cleanBeds);
	system("pause");
}



void adminShowWard(Ward *ward_head, Department *dept_head) {
	int allTotal = 0, allFree = 0, allUsed = 0, allClean = 0;
	Ward* w = ward_head;
	system("cls");
	printf("======================================== 病房资源看板 ========================================\n");
	printf("%-6s %-14s %-12s %-10s %-10s %-10s %-6s %-6s %-6s %-8s\n",
	       "ID", "病房名称", "科室", "病房类型", "护理等级", "房间类型", "总床", "占用", "空闲", "单价");
	printf("--------------------------------------------------------------------------------------------------------\n");

	while (w) {
		int total, freeBeds, usedBeds, cleanBeds;
		double rate;
		char dept_name[30] = "未知科室";

		// 获取科室名称
		Department* d = dept_head;
		while (d) {
			if (d->dept_id == w->dept_id) {
				strcpy(dept_name, d->dept_name);
				break;
			}
			d = d->next;
		}

		// 统计床位信息
		demoCountWardBeds(w, &total, &freeBeds, &usedBeds, &cleanBeds);
		if (total == 0) {
			total = w->total_bed;
			usedBeds = w->used_bed;
			freeBeds = total - usedBeds;
			if (freeBeds < 0)
				freeBeds = 0;
		}

		rate = total > 0 ? usedBeds * 100.0 / total : 0.0;
		allTotal += total;
		allFree += freeBeds;
		allUsed += usedBeds;
		allClean += cleanBeds;

		printf("%-6d %-14s %-12s %-10s %-10s %-10s %-6d %-6d %-6d %-8.2f\n",
		       w->ward_id,
		       w->ward_name,
		       dept_name,
		       getWardTypeName(w->type),
		       getCareLevelName(w->care_level),
		       getRoomTypeName(w->room_type),
		       total,
		       usedBeds,
		       freeBeds,
		       w->bed_price);
		w = w->next;
	}

	printf("--------------------------------------------------------------------------------------------------------\n");
	printf("总计: 总床位:%d | 占用:%d | 空闲:%d | 待清理:%d\n", allTotal, allUsed, allFree, allClean);
	demoPrintBedAdvice(allTotal, allUsed, allClean);
	system("pause");
}
