#pragma once
#include <iostream>
#include <fstream>
using namespace std;
int calculateScore(Player player)
{
    return player.hp - player.turns;
}
void saveScore(int score)
{
    ofstream file("scores.txt", ios::app);
    if (!file)
    {
        cout << "File error!" << endl;
        return;
    }
    file << score << endl;
    file.close();
}
void showBestScores()
{
    ifstream file("scores.txt");
    int best[5];
    int count = 0;
    int score;
    while (file >> score)
    {
        if (count < 5)
        {
            best[count] = score;
            count++;
        }
        else if (score > best[4])
        {
            best[4] = score;
        }
        for (int i = count - 1; i > 0; i--)
        {
            if (best[i] > best[i - 1])
            {
                int temp = best[i];
                best[i] = best[i - 1];
                best[i - 1] = temp;
            }
        }
    }
    file.close();
    cout << "----- BEST SCORES -----" << endl;
    if (count == 0)
    {
        cout << "No scores yet." << endl;
    }
    for (int i = 0; i < count; i++)
    {
        cout << i + 1 << ". " << best[i] << endl;
    }
}
