#include <iostream>
#include <vector>
#include <string>
#include <cstddef>
#include <limits>
int main()
{
    std::cout << "=================================\n";
    std::cout << "    PERSONAL EXPENSE TRACKER\n";
    std::cout << "=================================\n";
    int choice = {};
    double yourBudget = {};

    std::vector<std::string> expenseNames = {};
    std::vector<double> expenseAmounts = {};
    // loop for options
    while (choice != 6)
    {
        // options

        std::cout << "1. Add expense\n";
        std::cout << "2. View all expenses\n";
        std::cout << "3. View spending statistics\n";
        std::cout << "4. Set budget\n";
        std::cout << "5. View budget status\n";
        std::cout << "6. Exit\n";
        std::cout << "Enter your choice: ";
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            std::string expenseName = {};
            double expenseAmount = {};
            std::cout << "Adding expense\n";
            std::cout << "Enter expense name:";
            std::getline(std::cin >> std::ws, expenseName);
            std::cout << "Enter expense amount:";
            if (!(std::cin >> expenseAmount))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid amount. Please enter a number.\n";
                break;
            }
            if (expenseAmount <= 0)
            {
                std::cout << "Invalid amount. Expense must be greater than zero.\n";
            }
            else
            {
                expenseNames.push_back(expenseName);
                expenseAmounts.push_back(expenseAmount);
                std::cout << "Expense added successfully!\n";
            }

            break;
        }
        case 2:

            if (expenseAmounts.empty())
            {
                std::cout << "No expenses recorded yet.\n";
            }
            else
            {
                double expenseTotal = {};

                std::cout << "=================================\n";
                std::cout << "          ALL EXPENSES\n";
                std::cout << "=================================\n\n";

                for (std::size_t i = 0; i < expenseNames.size(); i++)
                {
                    std::cout << i + 1 << ". " << expenseNames[i] << " $" << expenseAmounts[i] << '\n';

                    expenseTotal += expenseAmounts[i];
                }

                std::cout << "\n=================================\n";
                std::cout << "Total Expenses: " << expenseNames.size() << '\n';
                std::cout << "Total Spent: $" << expenseTotal << '\n';
                std::cout << "=================================\n\n";
            }
            break;

        case 3:
            if (expenseAmounts.empty())
            {
                std::cout << "No expenses available for statistics.\n";
            }
            else
            {
                double expenseTotal = 0;
                std::size_t highestIndex = 0;
                std::size_t lowestIndex = 0;
                std::cout << "=================================\n";
                std::cout << "          SPENDING STATISTICS\n";
                std::cout << "=================================\n\n";
                for (std::size_t i = 0; i < expenseAmounts.size(); i++)
                {
                    expenseTotal += expenseAmounts[i];
                    if (expenseAmounts[i] > expenseAmounts[highestIndex])
                    {
                        highestIndex = i;
                    }
                    if (expenseAmounts[i] < expenseAmounts[lowestIndex])
                    {
                        lowestIndex = i;
                    }
                }
                std::cout << "Number of expenses: " << expenseAmounts.size() << '\n';
                std::cout << "Total Spending: $ " << expenseTotal << '\n';
                std::cout << "Average Expense: $" << expenseTotal / expenseAmounts.size() << '\n';
                std::cout << "Highest Expense: " << expenseNames[highestIndex] << " ($" << expenseAmounts[highestIndex] << ")\n";
                std::cout << "Lowest Expense: " << expenseNames[lowestIndex] << " ($" << expenseAmounts[lowestIndex] << ")\n";
            }
            break;

        case 4:
        {
            double newBudget = 0;

            std::cout << "=================================\n";
            std::cout << "           SET BUDGET\n";
            std::cout << "=================================\n\n";

            if (yourBudget > 0)
            {
                std::cout << "Current budget: $" << yourBudget << '\n';
            }

            std::cout << "Enter your budget: $";

            if (!(std::cin >> newBudget))
            {
                if (std::cin.eof() || std::cin.bad())
                {
                    return 0;
                }

                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Please enter a number.\n";
                break;
            }
            else if (newBudget <= 0)
            {
                std::cout << "Invalid budget. Budget must be greater than zero.\n";
            }
            else
            {
                yourBudget = newBudget;
                std::cout << "Budget successfully set to $" << yourBudget << '\n';
            }

            break;
        }
        case 5:
        {
            double totalSpent = 0;
            std::cout << "=================================\n";
            std::cout << "           BUDGET STATUS\n";
            std::cout << "=================================\n\n";
            if (yourBudget <= 0)
            {
                std::cout << "No budget has been set. Please select option 4 to set a budget.\n";
            }
            else
            {
                for (std::size_t i = 0; i < expenseAmounts.size(); i++)
                {
                    totalSpent += expenseAmounts[i];
                }
                double remainingBudget = yourBudget - totalSpent;
                double percentageUsed = (totalSpent / yourBudget) * 100;
                std::cout << "Budget: $" << yourBudget << '\n';
                std::cout << "Total spent: $" << totalSpent << '\n';
                std::cout << "Remaining budget: $" << remainingBudget << '\n';
                std::cout << "Budget used: " << percentageUsed << "%\n";
                std::cout << "\n=================================\n\n";
            }
             break;
        }

        

        case 6:
            std::cout << "Exiting Expense Tracker\n";
            break;
        default:
            std::cout << "Invalid choice\n";
            break;
        }
    }

    return 0;
}