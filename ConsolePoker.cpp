#include <vector>
#include <memory>
#include <iostream>
#include <bitset>

#include "Card.h"
#include "Player.h"
#include "WindowDrawer.h"

void printCard(Card* card)
{
    std::cout << card->GetRankString() << " of " << to_string(card->GetSuit()) << " bit reps " << std::bitset<8>(card->id) << std::endl;
}

std::vector<std::unique_ptr<Card>> g_deck;
std::array<Player, 2> g_players;

void InitializeDeck(std::vector<std::unique_ptr<Card>>& deck)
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

void ShuffleDeck(std::vector<std::unique_ptr<Card>>& deck)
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
        printCard(card.get());
    }

    {
        int i = 0;
        for (auto& player : g_players)
        {
            player.name = "Player " + std::to_string(++i);

            for (int i = 0; i < 5; ++i)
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
            current_player.SortHands();
            Draw(&current_player);
        }
        while (current_player.HandlePlayerTurn());

        while (current_player.hands.size() < 5)
        {
            current_player.hands.emplace_back(std::move(g_deck.back()));
            g_deck.pop_back();
        }

        current_player.SortHands();
    }

    Draw(nullptr);

    for (auto& player : g_players)
    {
        auto matching_hands = player.FindMatchingHandCategory();
        while (!matching_hands.empty())
        {
            auto match = matching_hands.top();
            matching_hands.pop();
            std::cout << player.name << ":" << to_string(match.first) << ", " << Card::GetRankString(match.second) << "\n";;
        }

        std::cout << "\n";
    }

    

    WindowDrawer::AwaitUserInput("Press any key to exit", "", 0);

    return 0;
}
