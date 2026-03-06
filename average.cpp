#include<iostream>
#include<cstdlib>

using namespace std;
int main(int argc , char*argv[]){

    if (argc == 1) {
        cout << "Please input numbers to find average." << endl;
        return 0;
    }

    double sum = 0.0;
    int count = 0;

    for (int i = 1; i < argc; ++i) {
        double number = atof(argv[i]);
        sum += number;
        count++;
    }
    
    if (count > 0) {
        cout << "---------------------------------"<< endl;
        cout  << "Average of " << count << " numbers = "<< sum / count << endl;
        cout << "---------------------------------" << endl;
    } else {
        cout <<"Please input numbers to find average." << endl;
    }

    return 0;
}
