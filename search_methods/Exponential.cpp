#include "Exponential.h"
#include "Participants.h"

#include <algorithm> 

namespace
{
    std::size_t binarySearch(
        const std::vector<int>& data,
        std::size_t left,
        std::size_t right,
        int target)
    {
        while (left <= right)
        {
            std::size_t mid = left + (right - left) / 2;

            if (data[mid] == target)
            {
                return mid;
            }

            if (data[mid] < target)
            {
                left = mid + 1;
            }
            else
            {
                if (mid == 0)
                {
                    break;
                }
                right = mid - 1;
            }
        }

        return NOT_FOUND;
    }
} 



std::size_t exponential_search(const std::vector<int>& data, const int& target)
{
    if (data.empty())
    {
        return NOT_FOUND;
    }

    if (data[0] == target)
    {
        return 0;
    }

    if (data[0] > target)
    {
        return NOT_FOUND;
    }

    std::size_t bound = 1;

    while (bound < data.size() && data[bound] <= target)
    {
        bound *= 2;
    }

    std::size_t left = bound / 2;
    std::size_t right = std::min(bound, data.size() - 1);

    return binarySearch(data, left, right, target);
}
