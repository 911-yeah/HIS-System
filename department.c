#include "department.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ===================== 读取科室链表 =====================
Department* readDepartment() {
    FILE* fp = fopen("txt/departments.txt", "r");
    if (!fp) {
        printf("  【科室】数据加载失败\n");
        return NULL;
    }

    Department *head = NULL, *tail = NULL;
    char buf[1024];
    fgets(buf, sizeof(buf), fp); // 跳过标题

    while (fgets(buf, sizeof(buf), fp)) {
        Department* node = (Department*)malloc(sizeof(Department));
        if (!node) {
            printf("  【科室】节点创建失败\n");
            continue;
        }

        int ret = sscanf(buf, "%d %s", &node->dept_id, node->dept_name);

        if (ret < 2) { free(node); continue; }

        node->doctor_list = NULL;
        node->medicine_list = NULL;
        node->ward_list = NULL;  // 补上 ward_list 初始化
        node->next = NULL;

        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }
    fclose(fp);
    printf("  【科室】数据加载完成\n");
    return head;
}

// ===================== 把所有医生绑定到对应科室（无报错版）=====================
void bindDoctorToDept(Department* dept_head, Doctor* doc_head) {
    if (!dept_head || !doc_head) {
        return;
    }

    // 清空所有科室的医生链表
    Department* dept = dept_head;
    while (dept) {
        dept->doctor_list = NULL;
        dept = dept->next;
    }

    // 正确遍历 + 绑定
    Doctor* doc = doc_head;
    while (doc) {
        doc->next_dept = NULL;

        dept = dept_head;
        while (dept) {
            if (dept->dept_id == doc->dept_id) {
                // 头插法绑定到科室
                doc->next_dept = dept->doctor_list;
                dept->doctor_list = doc;
                break;
            }
            dept = dept->next;
        }

        // 找不到科室 = 静默跳过，不打印任何错误
        doc = doc->next;
    }
}

// 绑定病房到科室（无报错版）
void bindWardToDept(Department *dept_head, Ward *ward_head)
{
    if (!dept_head || !ward_head) return;

    // 清空所有科室的病房链表
    Department *dept = dept_head;
    while (dept)
    {
        dept->ward_list = NULL;
        dept = dept->next;
    }

    Ward *ward = ward_head;
    while (ward)
    {
        ward->next_dept = NULL;

        dept = dept_head;
        while (dept)
        {
            if(dept->dept_id == ward->dept_id)
            {
                // 只用 next_dept，绝对不动全局的 next！
                ward->next_dept = dept->ward_list;
                dept->ward_list = ward;
                break;
            }
            dept = dept->next;
        }

        // 找不到科室 = 静默跳过
        ward = ward->next;
    }
}

// 绑定药品到科室（无报错正式版）
void bindMedicine(AppSystem* sys) {
    if (!sys || !sys->med_head) return;

    // 先清空所有科室的药品链表
    Department* dept = sys->dept_head;
    while (dept) {
        dept->medicine_list = NULL;
        dept = dept->next;
    }

    // 按科室绑定
    Medicine* m = sys->med_head;
    while (m) {
        dept = sys->dept_head;
        
        while (dept) {
            if (dept->dept_id == m->dept_id) {
                m->next_dept = dept->medicine_list;
                dept->medicine_list = m;
                break;
            }
            dept = dept->next;
        }
        
        // 找不到科室 = 静默跳过
        m = m->next;
    }
}
