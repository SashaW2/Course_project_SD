#include "stdafx.h"

namespace SA {
	bool checkRevert(std::string revertType, std::string functionType);
	bool checkFunctionName(std::string functionName);
	bool checkRecursion(std::string functionName, std::string calledFunctionName);
	void semantic_analysis(LT::LexTable& lextable, IT::IdTable idtable);
}