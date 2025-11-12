#include <iostream>
#include <cmath>
#include <vector>

using namespace std;

// Abstract base class
class Equation {
public:
    // Virtual function for finding roots
    virtual vector<double> findRoots() = 0;

    // Virtual destructor
    virtual ~Equation() {}

    // Function for printing roots
    void printRoots() {
        vector<double> roots = findRoots();
        if (roots.empty()) {
            cout << "Equation has no real roots" << endl;
        }
        else {
            cout << "Equation roots: ";
            for (double root : roots) {
                cout << root << " ";
            }
            cout << endl;
        }
    }
};

// Class for linear equations: ax + b = 0
class LinearEquation : public Equation {
private:
    double a, b;

public:
    LinearEquation(double a_val, double b_val) : a(a_val), b(b_val) {}

    vector<double> findRoots() override {
        vector<double> roots;

        if (a == 0) {
            if (b == 0) {
                // Infinite solutions
                cout << "Equation has infinite solutions" << endl;
            }
            else {
                // No solutions
                cout << "Equation has no solutions" << endl;
            }
            return roots;
        }

        
        double root = -b / a;
        roots.push_back(root);
        return roots;
    }

    void printEquation() {
        cout << "Linear equation: " << a << "x + " << b << " = 0" << endl;
    }
};

// Class for quadratic equations: ax² + bx + c = 0
class QuadraticEquation : public Equation {
private:
    double a, b, c;

public:
    QuadraticEquation(double a_val, double b_val, double c_val)
        : a(a_val), b(b_val), c(c_val) {}

    vector<double> findRoots() override {
        vector<double> roots;

        if (a == 0) {
            // Linear equation case
            LinearEquation linear(b, c);
            return linear.findRoots();
        }

        // Calculate discriminant
        double discriminant = b * b - 4 * a * c;

        if (discriminant > 0) {
            // Two distinct real roots
            double root1 = (-b + sqrt(discriminant)) / (2 * a);
            double root2 = (-b - sqrt(discriminant)) / (2 * a);
            roots.push_back(root1);
            roots.push_back(root2);
        }
        else if (discriminant == 0) {
            // One double root
            double root = -b / (2 * a);
            roots.push_back(root);
        }
        // If discriminant < 0 - no real roots

        return roots;
    }

    void printEquation() {
        cout << "Quadratic equation: " << a << "x² + " << b << "x + " << c << " = 0" << endl;
    }
};

// Demonstration
int main() {
    cout << "=== Demonstration of equation solving classes ===" << endl;

    // Testing linear equations
    cout << "\n--- Linear equations ---" << endl;

    LinearEquation linear1(2, -4);  // 2x - 4 = 0
    linear1.printEquation();
    linear1.printRoots();           // Root: 2

    LinearEquation linear2(0, 5);   // 0x + 5 = 0
    linear2.printEquation();
    linear2.printRoots();           // No solutions

    LinearEquation linear3(0, 0);   // 0x + 0 = 0
    linear3.printEquation();
    linear3.printRoots();           // Infinite solutions

    // Testing quadratic equations
    cout << "\n--- Quadratic equations ---" << endl;

    QuadraticEquation quad1(1, -5, 6);  // x² - 5x + 6 = 0
    quad1.printEquation();
    quad1.printRoots();                 // Roots: 3, 2

    QuadraticEquation quad2(1, -4, 4);  // x² - 4x + 4 = 0
    quad2.printEquation();
    quad2.printRoots();                 // Root: 2

    QuadraticEquation quad3(1, 2, 5);   // x² + 2x + 5 = 0
    quad3.printEquation();
    quad3.printRoots();                 // No real roots

    QuadraticEquation quad4(0, 2, -4);  // 2x - 4 = 0 (degenerate)
    quad4.printEquation();
    quad4.printRoots();                 // Root: 2

    // Using polymorphism
    cout << "\n--- Using polymorphism ---" << endl;

    Equation* equations[4];
    equations[0] = new LinearEquation(3, -9);        // 3x - 9 = 0
    equations[1] = new QuadraticEquation(1, -3, 2);  // x² - 3x + 2 = 0
    equations[2] = new QuadraticEquation(1, -2, 1);  // x² - 2x + 1 = 0
    equations[3] = new QuadraticEquation(1, 1, 1);   // x² + x + 1 = 0

    for (int i = 0; i < 4; i++) {
        equations[i]->printRoots();
        delete equations[i];
    }

    return 0;
}