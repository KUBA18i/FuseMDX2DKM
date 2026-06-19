#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "KPMDX.h"
#include "DKM.h"

extern DKM_file InsertMDX2DKM(const vector<string>& mdxpaths);
extern void WriteDKM(DKM_file NewDKM);