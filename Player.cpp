#include "Player.h"

#include <iostream>
void Player::PrintHands() const
{
    for (const auto& hand : hands)
    {
        std::cout << hand->GetRankString() << " of " << to_string(hand->GetSuit()) << "\n";
    }
}
void Player::SortHandsByRank()
{
    bool has_king = false;
    for (const auto& card : hands)
    {
        if (card->GetRank() == 13)
        {
            has_king = true;
            break;
        }
    }

    // We'll make ace as the last thing for the king!
    if (has_king)
    {
        for (const auto& card : hands)
        {
            if (card->GetRank() != 1)
                continue;

            card->SetRank(14);
        }
    }

    std::sort(hands.begin(), hands.end(),
              [](const std::unique_ptr<Card>& a, const std::unique_ptr<Card>& b)
              {
                  return a->GetRank() < b->GetRank();
              });
}
bool Player::HandlePlayerTurn()
{
    auto input = WindowDrawer::AwaitUserInput(name + "'s Move?", "0 to continue, 1 ~ 5 to discard", 1);
    if (input == "0")
    {
        return false;
    }

    auto it = input.begin();
    while (it != input.end())
    {
        auto c = *it;
        if (c < '0' || c > '5')
        {
            std::cout << "Invalid input: " << c << std::endl;
            return HandlePlayerTurn();
        }

        if (c == '0')
        {
            return false;
        }

        const auto discard_index_int = c - '0';
        if (discard_index_int == -1)
        {
            return true;
        }

        if (discard_index_int < 1 || discard_index_int > hands.size())
        {
            std::cout << "Invalid discard index " << discard_index_int << std::endl;
            return HandlePlayerTurn();
        }

        hands.erase(hands.begin() + discard_index_int - 1);
        ++it;
    }

    return true;
}
std::unique_ptr<WindowDrawer> Player::PlayerWindow(const bool show_flipped, const bool show_index)
{
    auto window = std::make_unique<WindowDrawer>(27, 7, name);
    int card_x = 2;
    int index = 1;
    for (const auto& hand : hands)
    {
        if (show_flipped) Card::DrawCardBackface(window.get(), card_x, 1);
        else hand->DrawCard(window.get(), card_x, 1);

        if (show_index) window->WriteChar(card_x + 1, 5, ('0' + index++));
        card_x += 5;
    }
    return window;
}
std::vector<Card*> Player::GetHandsByRankSort()
{
    SortHandsByRank();
    std::vector<Card*> sorted_hands;
    sorted_hands.reserve(hands.size());
    for (const auto& hand : hands)
    {
        sorted_hands.emplace_back(hand.get());
    }
    return sorted_hands;
}
std::vector<Card*> Player::GetHandsBySuitSort() const
{
    std::vector<Card*> sorted_hands;
    sorted_hands.reserve(hands.size());
    for (const auto& hand : hands)
    {
        sorted_hands.emplace_back(hand.get());
    }
    std::sort(sorted_hands.begin(), sorted_hands.end(),
              [](const Card* a, const Card* b)
              {
                  if (a->GetSuit() == b->GetSuit()) return a->GetRank() < b->GetRank();
                  return a->GetSuit() < b->GetSuit();
              }
        );
    return sorted_hands;
}
std::vector<std::pair<kPokerHands, unsigned short>> Player::FindMatchingPokerHands()
{
    auto rank_sorted = GetHandsByRankSort();

    std::vector<std::pair<kPokerHands, unsigned short>> matching_hands;
    for (const auto& hand : rank_sorted)
    {
        if (hand->GetRank() == 14)
        matching_hands.emplace_back(kPokerHands::kHighCard, hand->GetRank());
    }

    bool has_one_pair = false;
    int one_pair_rank = 0;
    for (auto i = 0; i < rank_sorted.size() - 1; ++i)
    {
        const auto hand = rank_sorted[i];
        if (hand->RankEquals(*rank_sorted[i + 1]))
        {
            matching_hands.emplace_back(kPokerHands::kOnePair, hand->GetRank());
            if (has_one_pair) matching_hands.emplace_back(kPokerHands::kTwoPair, hand->GetRank() < one_pair_rank ? one_pair_rank : hand->GetRank());

            has_one_pair = true;
            one_pair_rank = hand->GetRank();
        }

        if (i < rank_sorted.size() - 2 && hand->RankEquals(*rank_sorted[i + 2]))
        {
            matching_hands.emplace_back(kPokerHands::kThreeOfAKind, rank_sorted[i]->GetRank());
        }

        if (i < rank_sorted.size() - 3 && hand->RankEquals(*rank_sorted[i + 3]))
        {
            matching_hands.emplace_back(kPokerHands::kFourOfAKind, rank_sorted[i]->GetRank());
        }
    }

    if (rank_sorted[0] == rank_sorted[1] && rank_sorted[2] == rank_sorted[4] ||
        rank_sorted[0] == rank_sorted[2] && rank_sorted[3] == rank_sorted[4])
    {
        matching_hands.emplace_back(kPokerHands::kFullHouse, rank_sorted.back()->GetRank());
        matching_hands.emplace_back(kPokerHands::kFullHouse, rank_sorted.front()->GetRank());
    }

    bool has_straight = false;
    if (rank_sorted.back()->GetRank() - rank_sorted.front()->GetRank() == 4)
    {
        matching_hands.emplace_back(kPokerHands::kStraight, rank_sorted.back()->GetRank());
        has_straight = true;
    }

    const auto suit_sorted = GetHandsBySuitSort();
    bool has_flush = false;
    if (suit_sorted.back()->GetSuit() == suit_sorted.front()->GetSuit())
    {
        matching_hands.emplace_back(kPokerHands::kFlush, suit_sorted.back()->GetRank());
        has_flush = true;
    }

    if (has_straight && has_flush)
    {
        matching_hands.emplace_back(kPokerHands::kStraightFlush, suit_sorted.back()->GetRank());
    }

    std::sort(matching_hands.begin(), matching_hands.end(), [](const auto& a, const auto& b)
    {
        if (a.first == b.first) return a.second > b.second;
        return a.first > b.first;
    });

    return matching_hands;

    // auto is_flush = [&]()
    // {
    //     for (size_t i = 0; i < hands.size() - 1; ++i)
    //     {
    //         if (hands[i]->GetSuit() != hands[i + 1]->GetSuit())
    //         {
    //             return false;
    //         }
    //     }
    //     return true;
    // };
    //
    // auto is_straight = [&]()
    // {
    //     for (size_t i = 0; i < hands.size() - 1; ++i)
    //     {
    //         if (hands[0]->GetRank() != hands[i]->GetRank() + i)
    //         {
    //             return false;
    //         }
    //     }
    //     return true;
    // };
    //
    // auto is_straight_flush = [&]()
    // {
    //     return is_straight() && is_flush();
    // };
    //
    // if (is_straight_flush())
    // {
    //     return kHandCategory::kStraightFlush;
    // }
    //
    // if (is_straight())
    // {
    //     return kHandCategory::kStraight;
    // }
    //
    // if (is_flush())
    // {
    //     return kHandCategory::kFlush;
    // }
}
