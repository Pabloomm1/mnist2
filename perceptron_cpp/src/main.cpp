#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector> 

#include "../include/perceptron.h"

#define FILE_NAME "weights_"
#define MNIST_TRAIN_FILE "../../mnist/mnist_train.csv"
#define MNIST_TEST_FILE "../../mnist/mnist_test.csv"

using namespace std;
int main() {
    Perceptron* prcs[10];
    ifstream fl;
    stringstream fn;



    for (int i = 0; i != 10; i++) {
        *(prcs + i) = new Perceptron(i);
        fn << FILE_NAME << i;
        cout << fn.str() << endl;
        fl.open(fn.str(), ios::binary);
        if (!fl.is_open()) {

            cout << fn.str() << " is't opend\n";
            prcs[i]->read_data(MNIST_TRAIN_FILE); // and train
            prcs[i]->save_weights(fn.str());
        } else {
            cout << fn.str() << " is opend\n";
            prcs[i]->load_weights(fl);
            fl.close();
        }
        fn.str(string());
    }
    ifstream flt;
    string str;
    float rez = 0;
    float all =0;
    int arr_cnt = 0;
    flt.open(MNIST_TEST_FILE);
    if (!flt.is_open()) {
        cout << "не открыл тест";
        return 0;
    }
    float arr_test[IMG_SIZE];
    while (getline(flt, str)) {
        all++;
        if (prcs[str[0] - 0x30]->detect(str)) {
            rez++;
        }
    }
    
    

    for (int i = 0; i != 10; i++) {
        prcs[i]->get_statistic();
        prcs[i]->print_weights();
        delete *(prcs + i);
    }
    
}