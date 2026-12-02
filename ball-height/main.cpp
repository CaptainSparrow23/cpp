#include <iostream>

double getHeight();
double calculateHeight(double initialHeight, double time);
void outputHeight(double height, int time);

int main()
{
    // The ball starts at the height of the tower and is dropped from rest.
    double initialHeight = {getHeight()};

    // Report the height at one-second intervals, from 0 through 5 seconds.
    int time{};
    outputHeight(calculateHeight(initialHeight, time), time);
    time++;
    outputHeight(calculateHeight(initialHeight, time), time);
    time++;
    outputHeight(calculateHeight(initialHeight, time), time);
    time++;
    outputHeight(calculateHeight(initialHeight, time), time);
    time++;
    outputHeight(calculateHeight(initialHeight, time), time);
    time++;
    outputHeight(calculateHeight(initialHeight, time), time);

    return 0;
}

double getHeight()
{
    // Use meters so the input matches the units used in the gravity calculation.
    std::cout << "Enter the height of the tower in meters: ";
    double height;
    std::cin >> height;
    return height;
}

double calculateHeight(double initialHeight, double time)
{
    const double gravity = 9.8; // Acceleration due to gravity in m/s^2
    // Ignoring air resistance, a ball dropped from rest falls a distance of (1/2) * g * t^2.
    return initialHeight - (0.5 * gravity * time * time);
}

void outputHeight(double height, int time)
{
    if (height > 0)
    {
        std::cout << "At " << time << " seconds, the height of the ball is " << height << " meters." << std::endl;
    }
    else
    {
        // Zero or negative calculated heights mean the ball has reached the ground.
        std::cout << "At " << time << " seconds, the ball has hit the ground." << std::endl;
    }
}

