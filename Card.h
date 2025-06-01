#pragma once
#include <array>
#include <string>

#include "WindowDrawer.h"

typedef unsigned char Byte;

enum class kCardSuit : Byte
{
    kClubs = 0,
    kDiamonds = 1,
    kHearts = 2,
    kSpades = 3
};

inline const char* to_string(const kCardSuit e)
{
    switch (e)
    {
    case kCardSuit::kClubs: return "kClubs";
    case kCardSuit::kDiamonds: return "kDiamonds";
    case kCardSuit::kHearts: return "kHearts";
    case kCardSuit::kSpades: return "kSpades";
    default: return "unknown";
    }
}


struct Card
{
    constexpr static std::array<char[3], 14> kRankString = { "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
    constexpr static std::array<char[4], 4> kSuitString = { "C", "D", "H", "S" };
    constexpr static Byte kRankMask = 0x3F;
    constexpr static Byte kSuitMask = 0xC0;

    Byte id;

    Card(kCardSuit suit, const Byte rank)
    {
        id = static_cast<Byte>(static_cast<Byte>(suit) << 6);
        id |= rank;
    }

    unsigned short GetRank() const;

    std::string GetRankString() const;

    static std::string GetRankString(const unsigned short rank);

    kCardSuit GetSuit() const;

    std::string GetSuitString() const;

    bool RankEquals(const Card& other) const;

    bool SuitEquals(const Card& other) const;

    void DrawCard(const WindowDrawer* window, int x, int y) const;

    static void DrawCardBackface(const WindowDrawer* window, int x, int y);

    void SetRank(unsigned short rank);
};
