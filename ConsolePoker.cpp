#include <vector>
#include <memory>
#include <iostream>
#include <bitset>

#include "Card.h"
#include "Player.h"
#include "WindowDrawer.h"

static void PrintCard(const Card* card)
{
    std::cout << card->GetRankString() << " of " << to_string(card->GetSuit()) << " bit reps " << std::bitset<8>(card->id) << std::endl;
}

static std::vector<std::unique_ptr<Card>> g_deck;
static std::array<Player, 2> g_players;

static void InitializeDeck(std::vector<std::unique_ptr<Card>>& deck)
{
    deck.clear();
    deck.reserve(52);
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 13; ++j)
        {
            deck.emplace_back(std::make_unique<Card>(static_cast<kCardSuit>(i), j));
        }
    }
}

static void ShuffleDeck(std::vector<std::unique_ptr<Card>>& deck)
{
    for (int i = 0; i < 1000; ++i)
    {
        const int rand_index1 = rand() % deck.size(), rand_index2 = rand() % deck.size();
        if (rand_index1 == rand_index2) continue;
        std::swap(deck[rand_index1], deck[rand_index2]);
    }
}

void Draw(const Player* current_player)
{
    const WindowDrawer window(80, 25);
    int player_y = 2;
    for (auto& player : g_players)
    {
        window.Write(5, player_y, player.PlayerWindow(current_player != nullptr && player.name != current_player->name, current_player != nullptr && player.name == current_player->name).get());
        player_y += 10;
    }

    window.ClearAndDraw();
}

int main(int argc, char* argv[])
{
    srand(time(nullptr));
    InitializeDeck(g_deck);
    ShuffleDeck(g_deck);
    for (const auto& card : g_deck)
    {
        PrintCard(card.get());
    }

    {
        int i = 0;
        for (auto& player : g_players)
        {
            player.name = "Player " + std::to_string(++i);

            for (auto j = 0; j < 5; ++j)
            {
                player.hands.emplace_back(std::move(g_deck.back()));
                g_deck.pop_back();
            }
        }
    }

    for (auto& current_player : g_players)
    {
        do
        {
            current_player.SortHandsByRank();
            Draw(&current_player);
        }
        while (current_player.HandlePlayerTurn());

        while (current_player.hands.size() < 5)
        {
            current_player.hands.emplace_back(std::move(g_deck.back()));
            g_deck.pop_back();
        }

        current_player.SortHandsByRank();
    }

    std::vector<std::vector<std::pair<kPokerHands, unsigned short>>> player_poker_hands;
    player_poker_hands.reserve(g_players.size());
    for (auto& player : g_players)
    {
        player_poker_hands.emplace_back(player.FindMatchingPokerHands());
    }

    for (auto& player : g_players)
    {
        auto matching_hands = player.FindMatchingPokerHands();
        while (!matching_hands.empty())
        {
            auto match = matching_hands.back();
            matching_hands.pop_back();
            std::cout << player.name << ":" << to_string(match.first) << ", " << Card::GetRankString(match.second) << "\n";;
        }

        std::cout << "\n";
    }


    std::pair<kPokerHands, unsigned short>* best_hand;
    int best_hand_player_index = 0, current_hand_index = 0;
    bool has_conflict = false;
    do
    {
        best_hand = nullptr;
        best_hand_player_index = -1;
        for (auto i = 0; i < player_poker_hands.size(); ++i)
        {
            if (player_poker_hands[i].size() < current_hand_index) continue;
            const auto hand = &player_poker_hands[i][current_hand_index];

            if (best_hand == nullptr || hand->first >= best_hand->first)
            {
                if (best_hand != nullptr && hand->second < best_hand->second)
                {
                    continue;
                }

                if (best_hand != nullptr &&
                    hand->first == best_hand->first &&
                    hand->second == best_hand->second)
                {
                    std::cout << "found conflict of " << to_string(best_hand->first) << ", " << Card::GetRankString(best_hand->second) << "\n";
                    has_conflict = true;
                    continue;
                }

                best_hand = hand;
                best_hand_player_index = i;
                has_conflict = false;
                std::cout << "found new best hand " << to_string(hand->first) << ", " << Card::GetRankString(hand->second) << "\n";
            }
        }

        current_hand_index++;
    }
    while (has_conflict);

    Draw(nullptr);

    std::cout << "Best hand: " << to_string(best_hand->first) << " of " << Card::GetRankString(best_hand->second) << " from " << g_players[best_hand_player_index].name << std::endl;

    WindowDrawer::AwaitUserInput("Press any key to exit", "", 0);

    return 0;
}
