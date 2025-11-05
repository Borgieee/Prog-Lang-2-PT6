#include <iostream>
#include <cmath>
#include <conio.h>
#include <limits>
#include <string>

#define X_COORD 0
#define Y_COORD 1

// Input validation
int check_input(int min_val, int max_val)
{
    int user_input;
    do 
    {
        std::cin >> user_input;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (user_input < min_val || user_input > max_val) 
        {
            std::cout << "Enter number between " << min_val << " and " << max_val << ": ";
        }
    } while (user_input < min_val || user_input > max_val);
    return user_input;
}

// Check for yes input
bool check_yes_input()
{
    std::string user_input;
    std::cin >> user_input;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return (user_input == "yes" || user_input == "Yes" || user_input == "YES");
}

// Main menu input
int get_menu_input()
{
    int choice;
    do 
    {
        std::cout << "Choose HULA type:\n1) HULA Temperature from Time\n2) HULA Time from Temperature\nEnter choice: ";
        std::cin >> choice;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (choice < 1 || choice > 2) 
        {
            std::cout << choice << " is invalid!\n";
        }
    } while (choice < 1 || choice > 2);
    return choice;
}

// manghuhulang weather detector implementation
void do_manghuhulang_weather(bool &program_running) 
{
    // Data setup
    const int data_points = 5;
    double data[][data_points] = {
        {0, 1, 2, 3, 4},           // X values (time)
        {30, 28.85, 27.7, 26.55, 25.4}  // Y values (temperature)
    };
    
    std::cout << "Proceed to Data? Please type yes: ";
    bool show_data = check_yes_input();
    
    if (show_data) 
    {
        std::cout << "Data Points:\n";
        for (int i = 0; i < data_points; i++) 
        {
            std::cout << i + 1 << ") Time: " << data[X_COORD][i] << " | Temp: " << data[Y_COORD][i] << std::endl;
        }
    }
    
    // Calculate prediction
    double total_x = 0, total_y = 0;
    for (int i = 0; i < data_points; i++) 
    {
        total_x += data[X_COORD][i];
        total_y += data[Y_COORD][i];
    }
    
    double avg_x = total_x / data_points;
    double avg_y = total_y / data_points;
    
    double num = 0, denom = 0;
    for (int i = 0; i < data_points; i++) 
    {
        num += (data[X_COORD][i] - avg_x) * (data[Y_COORD][i] - avg_y);
        denom += (data[X_COORD][i] - avg_x) * (data[X_COORD][i] - avg_x);
    }
    
    double m = num / denom;
    double b = avg_y - m * avg_x;
    
    // Prediction
    int prediction_choice = get_menu_input();
    
    if (prediction_choice == 1) 
    {
        std::cout << "Enter time (0-23): ";
        int time_input = check_input(0, 23);
        double predicted_temp = m * time_input + b;
        std::cout << "NAHULAAN temperature: " << predicted_temp;
    } 
    else 
    {
        std::cout << "Enter temperature: ";
        double temp_input = check_input(-1000, 1000);
        double predicted_time = (temp_input - b) / m;
        if (predicted_time >= 0 && predicted_time <= 23) 
        {
            std::cout << "NAHULAAN time: " << predicted_time;
        } 
        else 
        {
            std::cout << "***TIME OUT OF RANGE***";
        }
    }
    
    // Continue?
    std::cout << "\nHULA another? Please type yes:: ";
    program_running = check_yes_input();
    std::cout << "------------------\n";
}

// Main function
int main() 
{
    bool running = true;
    
    std::cout << "***********************************\n";
    std::cout << "   MANGHUHULANG WEATHER DETECTOR\n";
    std::cout << "***********************************\n";
    
    do 
    {
        std::cout << "Manghuhulang Weather Detector\n";
        do_manghuhulang_weather(running);
        
    } while (running);
    
    std::cout << "PROGRAM ENDED";
    getch();
    return 0;
}