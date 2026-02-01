#include <fstream>
#include <string>
#include <sstream>
#include <vector>

#ifndef PERCEPTRON
#define PERCEPTRON

#define IMG_SIZE    784


using namespace std; 

class Perceptron {
        int num;
        float weights[IMG_SIZE];
        float bias;
        int pos_val;
        int fals_val;
        int all_val;
        int fals_all_val;
    public:
        Perceptron(int main_num);
        void load_weights(std::ifstream &fl);
        void save_weights(const std::string  fn);
        void train(const string &, bool positive);
        bool detect(const string &);
        void read_data(const char *);
        void print_weights(void);
        void get_statistic(void);
};

void str2flt(const string & a, float * arr_test);

#endif

