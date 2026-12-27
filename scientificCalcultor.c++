#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
using namespace std;

/* ---------- ABSTRACT BASE CLASS ---------- */
class Calculator {
private:
    ofstream history;

public:
    Calculator() {
        history.open("history.txt", ios::app);
    }
    virtual void calculate() = 0; // abstraction

    void save(string record) {
        history << record << endl;
    }

    virtual ~Calculator() {
        history.close();
    }
};

/* ---------- SIMPLE CALCULATOR ---------- */
class SimpleCalc : public Calculator {
public:
    void calculate() {
        int choice;
        double a, b;
       do{ cout << "\n=====PERFORM BASIC CALCULATION======\n";
        cout << "\n1.Add" << "\n2.Substract" << "\n3.Multiplication" << "\n4.Division" << "\n5.percentage" << "\n6.Mod(find remainder)" << "\n0.Return to home page\n";
        cout << "Enter your choice: ";
        cin >> choice;

        double res;
        if(choice<4&&choice>0){
            cout << "Enter first value: ";
            cin >> a;
            cout << "Enter second value: ";
            cin >>b;
            switch (choice)
            {
            case 1: res = a + b; break;
            case 2: res = a - b; break;
            case 3: res = a * b; break;
         default:
             return;}
        cout << "Result = " << res << endl;}
            if(choice>=4&&choice<7){
               cout << "Enter Divident value: ";
               cin >> a;
               cout<< "Enter Divisor value: ";
               cin>> b;
               if(b!=0){
               switch (choice)
               {
               case 4:   
                res=  a / b ;
                cout << "Quotient = " << res << endl;
                break;
               case 5:
                   res =(a / b) * 100 ;
                    cout << "Percentage = " << res<<" %" << endl;
                   break;
               case 6:
                       res = (int)a % (int)b;
                 cout << "Remainder = " << res << endl;
                 break;
                 default:
                     return;
                } 
            }else
                   {
                       cout << "Division by zero not allowed\n";
                   }
           }
       save("SimpleCalc Result: " + to_string(res));
       } while (choice != 0);
       
    }
};

/* ---------- ADVANCED CALCULATOR ---------- */
class AdvancedCalc : public Calculator {
public:
    void calculate() {
        int choice;
        double x;
       do{ cout << "\n=====PERFORM ADVANCE CALCULATION=====\n";
        cout << "\n1.Square Root\n" 
             << "2.Cube Root\n"
             << "3.Exponentiation(Power of a number)\n"
             << "4.log function\n"
             << "5.sin(x) (x in degree)\n"
             << "6.cos(x) (x in degree)\n"
             << "7.tan(x) (x in degree)\n"
             << "8.Factorial of x\n"
             <<"0.Return to home page\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 3) {
            double y;
            cout << "Enter base: ";
            cin >> x;
            cout<< "Enter power: ";
            cin >> y;
            cout << x<<" to the power of "<<y<< " = " << pow(x, y) << endl;
            save("Power Result"+to_string(pow(x,y)));
        } if(choice==8){ int n;
                           long long fact = 1;
                       
                           cout << "Enter a number: ";
                           cin >> n;
                       
                           if (n < 0) {
                               cout << "Factorial not defined for negative numbers\n";
                            }
                       
                           else{for (int i = 1; i <= n; i++) {
                               fact *= i;
                           }cout << "Factorial of "<<n<<" = " << fact << endl;}
                       
                           
                           save("Factorial calculated: "+ to_string(fact));
                    }
         if(choice>0&&choice<=7&&choice!=3) {
            cout << "Enter number: ";
            cin >> x;
            
            double res;
            double rad;rad = x * M_PI / 180;
            switch (choice) {
                case 1: res = sqrt(x); break;
                case 2: res = cbrt(x); break;
                case 4: res = log(x); break;
                case 5: res = sin(rad);
                     break;
                case 6: res = cos(rad);break;
                 case 7: res = tan(rad);
                    break;
                 default:
                    return;
                }
            cout << "Result = " << res << endl;
            save("AdvancedCalc Result" + to_string(res));
        }} while(choice!=0);
    }
};

/* ---------- LOGICAL CALCULATOR ---------- */
class LogicalCalc : public Calculator {
public:
    void calculate() {
        int a, b;
        cout << "\n=====PERFORM LOGICAL OPERATION=====\n";
        cout << "\nEnter first boolean values (0/1): ";
        cin >> a ;
        cout << "\nEnter first boolean values (0/1): ";
        cin >> b;
        cout << "AND = " << (a && b) << endl;
        cout << "OR  = " << (a || b) << endl;
        cout << "XOR = " << (a ^ b) << endl;

        save("Logical operation performed");
    }
};

/* ---------- DIGITAL CALCULATOR ---------- */
class DigitalCalc : public Calculator {
    
public:
    void calculate() {
        int choice;

        
            int n;
            cout << "\n=====NUMBER CONVERSION=====\n";
            cout << "\nEnter decimal number: ";
            cin >> n;
            int dec = n;
            string bin = "";
            

            do
            {
                cout << "\n1.Binary Number" << "\n2.Octal Number" << "\n3.Hexadecimal Number\n"
                     << "0.Reurn to home page\n";
                cout << "Enter your choices : ";
                cin >> choice;
                switch (choice)
                {
                case 1:
                    dec = n;
                    bin.clear();
                    while (dec > 0)
                    {
                        bin = to_string(dec % 2) + bin;
                        dec /= 2;
                    };
                    cout << "Binary number of " << n << ": " << bin << endl;
                    break;
                case 2:dec = n;
                    bin.clear();
                    while (dec > 0)
                    {
                        bin = to_string(dec % 8) + bin;
                        dec /= 8;
                    };
                    cout << "Octal number of " << n << ": " << bin << endl;
                    break;
                case 3:dec = n;
                    bin.clear();
                    while (dec > 0) {
        int remainder = dec % 16;
        if (remainder < 10) {
            bin = to_string(remainder) + bin;
        } else {
            char hexChar = 'A' + (remainder - 10);
            bin = hexChar + bin;
        }
        dec /= 16;
    }
    cout << "HexaDecimal number of " << n << ": " << bin<<endl;
    break;
        default: return;
        }
        save("Number convert : " + bin);
        } while (choice != 0)
        ;
       
         }
};

/* ---------- TEXTUAL PROBLEM SOLVER ---------- */
class TextSolver : public Calculator {
public:
    void calculate() {
        cout << "\n---------- TEXTUAL PROBLEM SOLVER ----------\n";
        cin.ignore();
        string q;
        cout << "(find area of circle, rectangle, triangle and simple interest)\n";
        cout << "\nEnter textual problem: ";
        getline(cin, q);

        if (q.find("area of circle") != string::npos) {
            double r;
            cout << "Enter radius: ";
            cin >> r;
            double area = 3.14 * r * r;
            cout << "Area = " << area << endl;
            save("Solved: Area of circle"+ to_string(area));
        } else if (q.find("simple interest") != string::npos) {
            double p, r, t;
            cout << "Principal: ";
            cin >> p;
            cout << "Rate (per year/month): ";
            cin >> r;
            cout << "Time (year/month): ";
            cin >> t;
            double si = (p * r * t) / 100;
            cout << "Simple interest = " << si << endl;
            save("Solved: Simple Interest: "+ to_string(si));
        } else if(q.find("area of rectangle") != string::npos){
            double x, y;
            cout << "Enter length: ";
            cin >> x;
            cout << "Enter breadth: ";
            cin >> y;
            double area = x * y;
            cout << "Area of rectangle: =" << area << endl;
            save("Solved:Area of rectangle" + to_string(area));
        }else if (q.find("area of triangle") != string::npos) {
            int choice;
    cout << "1. Using Base & Height\n";
    cout << "2. Using Heron's Formula\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        double base, height;
        cout << "Enter base: ";
        cin >> base;
        cout << "Enter height: ";
        cin >> height;
        double area = 0.5 * base * height;
        cout << "Area of triangle = " << area << endl;
        save("Area of triangle" + to_string(area));
    }
    else if (choice == 2) {
        double a, b, c;
        cout << "Enter three sides(a b c): ";
        cin >> a >> b >> c;

        // Triangle validation
        if (a + b > c && a + c > b && b + c > a) {
            double s = (a + b + c) / 2;
            double area = sqrt(s * (s - a) * (s - b) * (s - c));
            cout << "Area of triangle = " << area << endl;
            save("Area of triangle" + to_string(area));
        } else {
            cout << "Invalid triangle" << endl;
        }
    }
    else {
        cout << "Invalid choice" << endl;
    }
        }
    }
};

/* ---------- MAIN FUNCTION ---------- */
int main() {
    Calculator* calc;
    int choice;
   
    do {
        cout << "\n**********HOME PAGE**********\n";
        cout << "\n====== SMART OOP CALCULATOR ======\n";
        cout << "1.Simple\n2.Advanced\n3.Logical\n4.Digital\n5.Text Problem\n0.Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1: calc = new SimpleCalc(); break;
            case 2: calc = new AdvancedCalc(); break;
            case 3: calc = new LogicalCalc(); break;
            case 4: calc = new DigitalCalc(); break;
            case 5: calc = new TextSolver(); break;
            default: continue;
        }

        calc->calculate(); // polymorphism
        delete calc;

    } while (choice != 0);

    cout << "\nHistory saved in history.txt ✔\n";
    return 0;
}
