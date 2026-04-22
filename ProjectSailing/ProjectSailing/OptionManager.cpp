#include "OptionManager.h"

OptionManager& OptionManager::GetInstance() {
	static OptionManager instance;
	return instance;
}

