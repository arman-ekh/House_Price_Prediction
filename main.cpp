#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <cmath>
#include <algorithm>

using namespace std;


#define PRICE_INDEX 2
#define SQFT_LIVING 5
#define YEAR_BUILT 14
#define DATA_SET_SIZE 50


//lazy start
#define INIT_M 1
#define INIT_B 0

//learning rate
#define LEARNING_RATE 0.0001

//max tree depth 
#define MAX_DEPTH 5


enum Feature{
    AREA,
    ROOMS,
    AGE
};

struct house{
    double price;
    vector<double> features;

    house(double price , vector<double> features){
        this->price = price;
        this->features = features;
    };
};

vector<house*> data_set;

double m = INIT_M;
double b = INIT_B;

struct Node {
    Feature feature;       
    double split_value;    

    Node* left = nullptr;            
    Node* right = nullptr;           

    double prediction;    

    bool is_Leaf(){
        return left == nullptr && right == nullptr;
    }   
};


struct SplitResult {
    vector<house*> left;
    vector<house*> right;
};

struct BestSplit {
    Feature feature;
    double threshold;
    double mse = INFINITY;
    bool found = false;
};


void add_house_to_dataset(house* house){
    data_set.push_back(house);
}

bool read_file(string file_name) {
    fstream fin;
    fin.open(file_name, ios::in);

    if (fin.is_open()) {

        int index = 0;
        vector<string> row;
        string line, word;

        while (getline(fin, line)) {
            if (index > DATA_SET_SIZE) {
                break;
            }

            row.clear();
            stringstream ss(line);

            while (getline(ss, word, ',')) {
                row.push_back(word);
            }

            if(row.size() != 21) continue;
                
            double price =0;
            double sqft_living = 0;
            
            try{
                price = stod(row[PRICE_INDEX]);
                sqft_living = stod(row[SQFT_LIVING]);

                vector<double> features = {
                    sqft_living/1000
                };

                house* h = new house(price/1000, features);
                add_house_to_dataset(h);
                index++;

            }catch (const invalid_argument& e){
                cout << "invalid number\n";
            }
        

            
        }

        fin.close();
        return true;

    } else {
        cout << "file not found\n";
        cout << "example : .../House_Price_Prediction housing.csv --L\n";
        return false;
    }
}

double MSE(vector<double> predicted_price ){
    double sum = 0;
    for(int i = 0 ; i < DATA_SET_SIZE ; i++){
        house *h = data_set.at(i);
        double a_price = h->price;
        double p_price = predicted_price.at(i);
        sum += pow((p_price - a_price) , 2);
    }

    return sum / DATA_SET_SIZE;
}


//########################################################## Linear Regression

void predict_prices(vector<double>& predicted_price) {
    predicted_price.clear();

    for (size_t i = 0; i < data_set.size(); i++) {
        house* h = data_set[i];

        predicted_price.push_back(h->features[AREA] * m + b);
    }
}

double db(vector<double>& predicted_price){
    double sum = 0;
    for(int i = 0 ; i < predicted_price.size() ; i++){
        sum += (predicted_price.at(i) - data_set.at(i)->price);
    }
    return (2 * sum) / DATA_SET_SIZE;
}

double dw(vector<double>& predicted_price){
    double sum = 0;
    for(int i = 0 ; i < predicted_price.size() ; i++){
        house *h = data_set.at(i);
        sum += (predicted_price.at(i) - h->price) * h->features[AREA];
    }
    return ((2 * sum) / DATA_SET_SIZE);
}

void gradient_descent(double db , double dw){
    b-= (db * LEARNING_RATE);
    m-= (dw * LEARNING_RATE);
}

//########################################################## Decision Tree Regression


string feature_to_string(Feature feature) {
    switch (feature) {
        case AREA:  return "AREA";
        case ROOMS: return "ROOMS";
        case AGE:   return "AGE";
        default:    return "UNKNOWN";
    }
}

void delete_tree(Node* node) {
    if (node == nullptr) return;

    delete_tree(node->left);
    delete_tree(node->right);

    cout << "Feature: " << feature_to_string(node->feature) << endl;
    delete node;
}


vector<double> extract_thresholds(vector<house*>& houses,Feature feature) {
    vector<double> values;

    for (house* h : houses) {
        values.push_back(h->features[feature]);
    }

    sort(values.begin(), values.end());

    vector<double> thresholds;

    for (size_t i = 0; i + 1 < values.size(); i++) {

        if (values[i] == values[i + 1])
            continue;

        double threshold =
            (values[i] + values[i + 1]) / 2.0;

        thresholds.push_back(threshold);
    }

    return thresholds;
}

SplitResult split_node_houses(vector<house*> houses , Feature feature , double threshold){
    SplitResult result;

    for (house* h : houses) {
        if (h->features[feature] <= threshold) {
            result.left.push_back(h);
        }
        else {
            result.right.push_back(h);
        }
    }

    return result;
}


double calculate_mean(vector<house*>& houses) {

    double sum = 0;

    for (house* h : houses)
        sum += h->price;

    return sum / houses.size();
}


double calculate_mse(vector<house*>& houses,double prediction) {

    double sum = 0;

    for (house* h : houses)
        sum += pow(h->price - prediction, 2);

    return sum / houses.size();
}

BestSplit find_best_split(vector<house*>& houses) {

    BestSplit best;

    for (int i = AREA; i <= AREA; i++) {

        Feature feature = static_cast<Feature>(i);

        vector<double> thresholds = extract_thresholds(houses, feature);

        for (double t : thresholds) {

            SplitResult s = split_node_houses(houses, feature, t);

            if (s.left.empty() || s.right.empty())
                continue;

            double left_mean = calculate_mean(s.left);
            double right_mean = calculate_mean(s.right);

            double left_mse =calculate_mse(s.left, left_mean);

            double right_mse =calculate_mse(s.right, right_mean);

            double split_mse =(left_mse * s.left.size() + right_mse * s.right.size()) / houses.size();

            if (split_mse < best.mse) {
                best.feature = feature;
                best.threshold = t;
                best.mse = split_mse;
                best.found = true;
            }
        }
    }

    return best;
}


Node* build_tree(vector<house*>& houses, int depth) {
    if (depth >= MAX_DEPTH || houses.size() < 2) {
        Node* leaf = new Node();
        leaf->prediction = calculate_mean(houses);
        return leaf;
    }

    BestSplit best = find_best_split(houses);

    if (!best.found) {
        Node* leaf = new Node();
        leaf->prediction = calculate_mean(houses);
        return leaf;
    }

    SplitResult s = split_node_houses(houses,best.feature,best.threshold);

    Node* node = new Node();

    node->feature = best.feature;
    node->split_value = best.threshold;

    node->left = build_tree(s.left, depth + 1);
    node->right = build_tree(s.right, depth + 1);

    return node;
}


double predict(Node* node, house* h) {
    if (node->is_Leaf()) return node->prediction;

    if (h->features[node->feature] <= node->split_value){
        return predict(node->left, h);
    }

    return predict(node->right, h);
}



int main(int argc, char* argv[]){
    
    if (argc < 3) {
        cout << "Usage: ./program <dataset.csv> <--L | --DT>\n";
        return 1;
    }

    string file_name = argv[1];
    string algorithm = argv[2];

    if (algorithm != "--L" && algorithm != "--DT") {
        cout << "Invalid algorithm flag!\n";
        return 1;
    }

    bool file_read = read_file( file_name);
    if(!file_read) return 0;
    
   
    if(algorithm == ("--L")){
        
        vector<double> predicted_price;
        predict_prices(predicted_price);
        cout << "initial MSE : "<<MSE(predicted_price) << "\n";

        for(int i = 0 ; i < 1000000 ; i++){
            predict_prices(predicted_price);
            double b_gradient = db(predicted_price);
            double m_gradient = dw(predicted_price);
            gradient_descent(b_gradient,m_gradient);    

            if(i % 100000 ==0) cout << "MSE : "<<MSE(predicted_price) << " | m: " << m
             << " | b: " << b << endl;
            //cout << "m: " << m << " b: "<< b <<endl;
        }


        predict_prices(predicted_price);
        cout << "final MSE : "<<MSE(predicted_price) << "\n";


        for(double price : predicted_price){
            cout << price << endl;
        }
    }else if (algorithm == "--DT"){
        Node* root = build_tree(data_set, 0);

        for (house* h : data_set) {
            cout << "Actual: " << h->price << " | Predicted: " << predict(root, h) << endl;
        }

        delete_tree(root);
    }

    

    //for (house* h : data_set) {
    //    if (h != nullptr) {
    //        cout << h->price << endl;
    //    }
    //}  
    
    for (house* h : data_set) {
        delete h;
    }

    data_set.clear();

    return 0;
}