#include "ruleset.hpp"

const RuleSet* RuleSet::activeRules = nullptr;

// CONCEPT: static member functions
void RuleSet::setActive(const RuleSet* rules) {
    activeRules = rules;
}

const RuleSet& RuleSet::active() {
    static ClassicRules defaultRules;      // used when nothing is set
    if (activeRules == nullptr) {
        return defaultRules;
    }
    return *activeRules;
}

// ---------- ClassicRules ----------
bool ClassicRules::canLeaveHome(int dice) const {
    return dice == 6;
}
bool ClassicRules::grantsExtraTurn(int dice) const {
    return dice == 6;
}
std::string ClassicRules::getName() const {
    return "Classic";
}

// ---------- QuickRules ----------
bool QuickRules::canLeaveHome(int dice) const {
    return dice == 1 || dice == 6;
}
bool QuickRules::grantsExtraTurn(int dice) const {
    return dice == 6;
}
std::string QuickRules::getName() const {
    return "Quick";
}