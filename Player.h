#pragma once
#include <memory>
#include <vector>
#include <algorithm>

#include "Card.h"

enum class kPokerHands : std::uint8_t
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


inline const char* to_string(const kPokerHands e)
{
    switch (e)
    {
    case kPokerHands::kHighCard: return "kHighCard";
    case kPokerHands::kOnePair: return "kOnePair";
    case kPokerHands::kTwoPair: return "kTwoPair";
    case kPokerHands::kThreeOfAKind: return "kThreeOfAKind";
    case kPokerHands::kStraight: return "kStraight";
    case kPokerHands::kFlush: return "kFlush";
    case kPokerHands::kFullHouse: return "kFullHouse";
    case kPokerHands::kFourOfAKind: return "kFourOfAKind";
    case kPokerHands::kStraightFlush: return "kStraightFlush";
    case kPokerHands::kFiveOfAKind: return "kFiveOfAKind";
    }

    throw "unknown poker hand";
}

class Player
{
public:
    std::string name;
    std::vector<std::unique_ptr<Card>> hands;

    void PrintHands() const;
    void SortHandsByRank();
    bool HandlePlayerTurn();
    std::unique_ptr<WindowDrawer> PlayerWindow(bool show_flipped = false, bool show_index = false);
    std::vector<Card*> GetHandsByRankSort();
    std::vector<Card*> GetHandsBySuitSort() const;
    std::vector<std::pair<kPokerHands, unsigned short>> FindMatchingPokerHands();
};
