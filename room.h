#ifndef ROOM_H
#define ROOM_H

#include "common.h"

// ²¡·¿
Ward* readWard();
void saveWard(Ward* head);

// ´²Î»
Bed* readBed();
void saveBed(Bed* head);

// °ó¶¨
void bindBedToWard(Ward* ward_head, Bed* bed_head);

#endif
