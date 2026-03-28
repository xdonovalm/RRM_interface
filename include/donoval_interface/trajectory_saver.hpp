#pragma once

#include <fstream>
#include <vector>

class TrajectorySaver
{
public:
    static bool savePoint(int id, const std::vector<double>& joints, double velocity)
    {
        if (joints.size() < 3) {
            return false;
        }

        std::ofstream file("trajectory.txt", std::ios::app);
        if (!file.is_open()) {
            return false;
        }

        file << id << " "
             << joints[0] << " "
             << joints[1] << " "
             << joints[2] << " "
             << velocity << std::endl;

        file.close();
        return true;
    }
};