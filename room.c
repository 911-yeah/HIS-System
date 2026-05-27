#include "room.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ========================= 读病房 =========================
Ward* readWard() {
    FILE* fp = fopen("txt/ward.txt", "r");
    if (!fp) {
        printf("  【病房】数据加载失败\n");
        return NULL;
    }

    Ward* head = NULL;
    Ward* tail = NULL;
    char buf[1024];
    fgets(buf, sizeof(buf), fp); // 跳过标题

    while (fgets(buf, sizeof(buf), fp)) {
        Ward* w = (Ward*)malloc(sizeof(Ward));
        if (!w) {
            printf("  【病房】节点创建失败\n");
            continue;
        }

        int ret = sscanf(buf, "%d %d %s %d %d %d %d %d %f",
            &w->ward_id,
            &w->dept_id,
            w->ward_name,
            &w->type,
            &w->care_level,
            &w->room_type,
            &w->total_bed,
            &w->used_bed,
            &w->bed_price
        );

        if (ret < 9) { free(w); continue; }
        w->bed_list = NULL;
        w->next = NULL;

        if (!head) head = tail = w;
        else { tail->next = w; tail = w; }
    }
    fclose(fp);
    printf("  【病房】数据加载完成\n");
    return head;
}

// ========================= 读床位 =========================
Bed* readBed() {
    FILE* fp = fopen("txt/bed.txt", "r");
    if (!fp) {
        printf("  【床位】数据加载失败\n");
        return NULL;
    }

    Bed* head = NULL;
    Bed* tail = NULL;
    char buf[1024];
    fgets(buf, sizeof(buf), fp); // 跳过标题

    while (fgets(buf, sizeof(buf), fp)) {
        Bed* b = (Bed*)malloc(sizeof(Bed));
        if (!b) {
            printf("  【床位】节点创建失败\n");
            continue;
        }

        int ret = sscanf(buf, "%d %d %s %d %d",
            &b->bed_id,
            &b->ward_id,
            b->bed_no,
            &b->status,
            &b->patient_id
        );

        if (ret < 5) { free(b); continue; }
        b->next = NULL;
        b->next_ward = NULL;

        if (!head) head = tail = b;
        else { tail->next = b; tail = b; }
    }
    fclose(fp);
    printf("  【床位】数据加载完成\n");
    return head;
}

// ========================= 绑定床位到病房（修复版）=========================
void bindBedToWard(Ward* ward_head, Bed* bed_head) {
    if (!ward_head || !bed_head) return;

    // 清空所有病房的床位链表
    Ward* w = ward_head;
    while (w) {
        w->bed_list = NULL;
        w = w->next;
    }

    Bed* b = bed_head;
    while (b) {
        // ======================== 修复点！=========================
        b->next_ward = NULL;  // 必须加！必须加！必须加！
        // =========================================================

        w = ward_head;
        int found = 0;
        while (w) {
            if (w->ward_id == b->ward_id) {
                found = 1;
                break;
            }
            w = w->next;
        }

        if (w) {
            b->next_ward = w->bed_list;
            w->bed_list = b;
        }

        // 只有绑定失败才提示
        if (!found) {
            printf("  【床位绑定失败】ID：%d，未找到对应病房（ward_id=%d）\n", b->bed_id, b->ward_id);
        }

        b = b->next;
    }
}

// ========================= 保存病房 =========================
void saveWard(Ward* head) {
    FILE* fp = fopen("txt/ward.txt", "w");
    if (!fp) {
        printf("  【病房】数据保存失败\n");
        return;
    }

    fprintf(fp, "病房ID 科室ID 病房名称 类型 护理等级 房型 总床位 已用床位 床位单价\n");
    while (head) {
        fprintf(fp, "%d %d %s %d %d %d %d %d %.1f\n",
            head->ward_id,
            head->dept_id,
            head->ward_name,
            head->type,
            head->care_level,
            head->room_type,
            head->total_bed,
            head->used_bed,
            head->bed_price);
        head = head->next;
    }
    fclose(fp);
}

// ========================= 保存床位 =========================
void saveBed(Bed* head) {
    FILE* fp = fopen("txt/bed.txt", "w");
    if (!fp) {
        printf("  【床位】数据保存失败\n");
        return;
    }

    fprintf(fp, "床位ID 病房ID 床位号 状态 绑定患者ID\n");
    while (head) {
        fprintf(fp, "%d %d %s %d %d\n",
            head->bed_id,
            head->ward_id,
            head->bed_no,
            head->status,
            head->patient_id);
        head = head->next;
    }
    fclose(fp);
}