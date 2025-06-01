#define var auto

#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include <algorithm>
#include <stack>

#include "Card.h"

enum class kHandCategory
{
    kHighCard,
    kOnePair,
    kTwoPair,
    kThreeOfAKind,
    kStraight,
    kFlush,
    kFullHouse,
    kFourOfAKind,
    kStraightFlush,
    kFiveOfAKind,
};


inline const char* to_string(const kHandCategory e)
{
    switch (e)
    {
    case kHandCategory::kHighCard: return "kHighCard";
    case kHandCategory::kOnePair: return "kOnePair";
    case kHandCategory::kTwoPair: return "kTwoPair";
    case kHandCategory::kThreeOfAKind: return "kThreeOfAKind";
    case kHandCategory::kStraight: return "kStraight";
    case kHandCategory::kFlush: return "kFlush";
    case kHandCategory::kFullHouse: return "kFullHouse";
    case kHandCategory::kFourOfAKind: return "kFourOfAKind";
    case kHandCategory::kStraightFlush: return "kStraightFlush";
    case kHandCategory::kFiveOfAKind: return "kFiveOfAKind";
    }

    throw "unknown hand category";
}

class Player
{
public:
    std::string name;
    std::vector<std::unique_ptr<Card>> hands;

    void PrintHands() const;
    void SortHands();
    bool HandlePlayerTurn();
    std::unique_ptr<WindowDrawer> PlayerWindow(bool show_flipped = false, bool show_index = false);
    std::vector<std::pair<kHandCategory, int>> FindMatchingHandCategory();
};
