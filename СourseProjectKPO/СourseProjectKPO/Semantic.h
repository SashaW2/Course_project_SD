#include "stdafx.h"

namespace SA {
	bool checkRevert(std::string revertType, std::string functionType);
	bool checkFunctionName(std::string functionName);
	bool checkRecursion(std::string functionName, std::string calledFunctionName);
	bool checkFieldOfView(IT::Entry id, std::string fieldOfView);
	bool checkValue(IT::Entry value);
	void semantic_analysis(LT::LexTable& lextable, IT::IdTable idtable);
}