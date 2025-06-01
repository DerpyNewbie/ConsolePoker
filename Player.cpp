#include "Player.h"
void Player::PrintHands() const
{
    for (const auto& hand : hands)
    {
        std::cout << hand->GetRankString() << " of " << to_string(hand->GetSuit()) << "\n";
    }
}
void Player::SortHands()
{
    bool has_king = false;
    for (auto& card : hands)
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

    var it = input.begin();
    while (it != input.end())
    {
        var c = *it;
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
std::vector<std::vector<kHandCategory, int>> Player::FindMatchingHandCategory()
{
    SortHands();

    std::vector<std::pair<kHandCategory, int>> matching_hands;
    for (const auto& hand : hands)
    {
        matching_hands.emplace_back(kHandCategory::kHighCard, hand->GetRank());
    }

    bool has_one_pair = false;
    int one_pair_rank = 0;
    for (int i = 0; i < hands.size() - 1; ++i)
    {
        const auto hand = hands[i].get();
        if (hand->RankEquals(*hands[i + 1]))
        {
            matching_hands.emplace_back(kHandCategory::kOnePair, hand->GetRank());
            if (has_one_pair) matching_hands.emplace_back(kHandCategory::kTwoPair, hand->GetRank() < one_pair_rank ? one_pair_rank : hand->GetRank());

            has_one_pair = true;
            one_pair_rank = hand->GetRank();
        }

        if (i < hands.size() - 2 && hand->RankEquals(*hands[i + 2]))
        {
            matching_hands.emplace_back(kHandCategory::kThreeOfAKind, hands[i]->GetRank());
        }

        if (i < hands.size() - 3 && hand->RankEquals(*hands[i + 3]))
        {
            matching_hands.emplace_back(kHandCategory::kFourOfAKind, hands[i]->GetRank());
        }
    }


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
