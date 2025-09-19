#include <stdio.h>
#include <stdbool.h>
#include <math.h>

struct BitBoolArray {
	void* bitBool;
	int count;
};

int MathCeil(int numinator, int denominator) {
	return numinator / denominator + (numinator % denominator == 0 ? 0 : 1);
}

void BitBoolSet(struct BitBoolArray* array, bool value, int index) {
	if (index < 0 || index >= array->count) {
		printf("Warning: trying to access outside array");
		return;
	}
	int byteJumps = index / 8;
	int bitJumps = index % 8;
	void* movedPtr = (char*)(array->bitBool)+ byteJumps;
	if (value)
		*(char*)movedPtr |= 1 << bitJumps;
	else
		*(char*)movedPtr &= ~(1 << bitJumps);
}

void BitBoolSetAll(struct BitBoolArray* array, bool value) {
	for (int i = 0; i < MathCeil(array->count, 8); i++)
	{
		if (value)
			*((char*)(array->bitBool) + i) = 255;
		else
			*((char*)(array->bitBool) + i) = 0;
	}
}

bool BitBoolGet(struct BitBoolArray* array, int index) {
	if (index < 0 || index >= array->count) return false;
	int byteJumps = index / 8;
	int bitJumps = index % 8;
	void* movedPtr = (char*)(array->bitBool) + byteJumps;
	return *(char*)movedPtr & (1 << bitJumps);
}

void BitBoolPrint(struct BitBoolArray* array) {
	for (int i = 0; i < array->count; i++)
	{
		if (BitBoolGet(array, i)) printf("1");
		else printf("0");
	}
}

int main() {
	int count = 32;
	void* ptr = malloc(MathCeil(count, 8));
	struct BitBoolArray bitBool;
	bitBool.bitBool = &ptr;
	bitBool.count = 32;
	printf("%d\n", MathCeil(1, 8));
	for (int i = 0; i < count; i++)
	{
		BitBoolSetAll(&bitBool, false);
		BitBoolSet(&bitBool, 1, i);
		BitBoolPrint(&bitBool);
		printf("\n");
	}
}