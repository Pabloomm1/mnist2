#include "../include/perceptron.h"
#include <fstream>
#include <iostream>
#include <string>
#include <string.h>
#include <iostream>
#include <iomanip>

using namespace std;

void str2flt(const string & str, float * arr_test) {
    char cur = 0;
    int j = 2;
    int arr_cnt = 0;
    for ( ; j <  str.length() ; j++) {
        if (str[j] != ',') {
            cur = cur * 10 + str[j] - 0x30;
        } else {
            arr_test[arr_cnt++] = cur / 255.0;
            cur = 0;
        }
    }
}

Perceptron::Perceptron(int main_num) {
    num = main_num;
    bias = 0.2;
    pos_val = 0;
    fals_val = 0;
    all_val = 0;
    fals_all_val = 0;
}


void Perceptron::load_weights(std::ifstream &fl) {
    fl.read(reinterpret_cast<char*>(weights), IMG_SIZE * sizeof(float));
}

void Perceptron::save_weights(const std::string fn) {
    ofstream wf;
    wf.open(fn, ios::binary);
    for (float x : weights) {
        wf.write ( reinterpret_cast<const char *> (&x), sizeof(float) );
    }
    wf.close();
}   


void Perceptron::train(const string & arr,bool positive) {
    bool prediction = detect(arr);
    char hold;
    if (positive && !prediction) {
        for (int i = 0 ; i < IMG_SIZE; i++) {
            hold = arr[i] - 0x30;
            if (hold) {
                weights[i] += hold / 255.0;
            }
        }
    }
    if (!positive && prediction) {
        for (int i = 0 ; i < IMG_SIZE; i++) {
            hold = arr[i] - 0x30;
            if (hold) {
                weights[i] -= hold / 255.0;
            }   
        }
    }

}

bool Perceptron::detect(const string & arr) {
    float arr_flt[IMG_SIZE];
    str2flt(arr, arr_flt);
    float score = 0;
    for (size_t i = 0; i < IMG_SIZE; i++) {
        score += weights[i] * (arr_flt[i]) + bias;
    }
    if (arr[0] - 0x30 == num) {
        all_val++;
        if (score >= 0.0f)
            pos_val++;
    }
   
    
    return score >= 0.0f;

}

void Perceptron::read_data(const char * fn) {
    ifstream fl;
    string line;
    fl.open(fn);
    if (!fl.is_open()) {
        cout << "не открыл";
        return ;
    }
    
    while (getline(fl, line)) {
        train(line, line[0] - 0x30 == num);
    }
}

void Perceptron::print_weights(void) {
    float amx = 0;
    float imn = 0;
    for (int i = 0; i != IMG_SIZE; i++) {
        //cout << fixed << setprecision(2) <<weights[i] << (i % 28 ?  ' ' : '\n');
        if (weights[i] > amx) {
            amx = weights[i];
        }
        if (weights[i] < imn) {
            imn = weights[i];
        }
    }
    cout << "max :" << amx << '\t' << "min :" << imn << endl;
}
void Perceptron::get_statistic(void) {
    cout << " main num :" << num << endl;
    cout << "accuracy :" <<fixed << setprecision(1) << (float)pos_val / all_val * 100  << '%' << endl;
    cout << "pos / all :" << pos_val << ' ' << all_val << endl;
    
}