#ifndef WARD_MANAGER_H
#define WARD_MANAGER_H

#include "common.h"

// 病房管理主菜单
void adminWardManager(AppSystem *sys, Department *dept_head);
// 病房
void adminAddWard(AppSystem *sys);
void adminEditWard(AppSystem *sys);
void adminDeleteWard(AppSystem *sys);

// 床位
void adminAddBed(AppSystem *sys);
void adminEditBed(AppSystem *sys);
void adminDeleteBed(AppSystem *sys);
void adminShowWard(Ward* ward_head, Department* dept_head);
void adminShowBed(Bed* bed_head);
#endif
