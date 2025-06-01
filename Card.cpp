#include "Card.h"

unsigned short Card::GetRank() const
{
    return id & kRankMask;
}
std::string Card::GetRankString() const
{
    return kRankString[GetRank()];
}
std::string Card::GetRankString(const unsigned short rank)
{
    return kRankString[rank];
}
kCardSuit Card::GetSuit() const
{
    return static_cast<kCardSuit>(id >> 6);
}
std::string Card::GetSuitString() const
{
    return kSuitString[(int)GetSuit()];
}
bool Card::RankEquals(const Card& other) const
{
    return ((id ^ other.id) & kRankMask) == 0;
}
bool Card::SuitEquals(const Card& other) const
{
    return ((id ^ other.id) & kSuitMask) == 0;
}
void Card::DrawCard(const WindowDrawer* window, int x, int y) const
{
    WindowDrawer card_drawer(3, 3);
    card_drawer.Write(0, 0, GetRankString());
    card_drawer.Write(1, 1, GetSuitString());

    window->Write(x, y, &card_drawer, true);
}
void Card::DrawCardBackface(const WindowDrawer* window, int x, int y)
{
    const WindowDrawer card_drawer(3, 3);
    window->Write(x, y, &card_drawer, true);
}
void Card::SetRank(const unsigned short rank)
{
    id = (kSuitMask & id) | (rank & kRankMask);
}
