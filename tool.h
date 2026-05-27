#ifndef TOOL_H
#define TOOL_H

#include "common.h"

// ∞≤»´ ‰»Î 
int putin_int_retry();
float putin_float_retry();

void safe_input_str(const char* prompt, char* field, int max_len);
int is_valid_digit(const char* str);
void safe_input_int(const char* prompt, int* field); 

void saveMedicine(Medicine* head);
void saveDrugOrder(DrugOrder* head);
void saveDrugItem(DrugItem* head);
void saveAllDrugData(AppSystem *sys);
void saveStockLog(StockLog* head);
#endif

