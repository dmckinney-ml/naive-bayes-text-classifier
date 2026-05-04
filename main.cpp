#include "csvstream.h"
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <iterator>
#include <cassert>  //assert
#include <utility>
#include <set>
#include <cmath>

using namespace std;

class Classifier {
public:
    
    void read_in_csv(int argc, string input) {
        csvstream csvin(input);
        if (argc == 4) {
            cout << "training data:" << endl;
        }
        while (csvin >> row) {
            ++number_of_posts;
            for (auto &i : row) {
                const string &column_name = i.first;
                if (column_name == "content") {
                    string datum = i.second;
                    if (argc == 4) {
                        cout << ", content = " << datum << "\n";
                    }
                    num_of_unique_words(datum, label);
                }
                else if (column_name == "tag") {
                    string datum = i.second;
                    if (argc == 4) {
                        cout << "  label = " << datum;
                    }
                    label = i.second;
                    num_labels(datum);
                }
            }
        }
        cout << "trained on " << number_of_posts << " examples" << endl;
        /*if (argc == 4) {
            cout << "vocabulary size = " << count_unique_words.size()
            << endl << endl;
            training_data_info();
        }
        if (argc == 3) {
            cout << endl;
        }*/
    }
    void args(int argc) {
        if (argc == 4) {
            cout << "vocabulary size = " << count_unique_words.size()
            << endl << endl;
            training_data_info();
        }
        if (argc == 3) {
            cout << endl;
        }
    }
    
    
    void training_data_info() {
        cout << "classes:" << endl;
        for (auto &it : count_label) {
            double log_prior = log(double(it.second
                                          / double(number_of_posts)));
            cout << "  " << it.first << ", " << it.second
            << " examples, log-prior = " << log_prior << endl;
        }
        cout << "classifier parameters:" << endl;
        //auto it = word_label_occurences.begin();
        //while (it != word_label_occurences.end()) {
        for(auto &it : word_label_occurences) {
            int num_posts = count_label[it.first];
            //auto it_inner = it.second.begin();
            //while (it_inner != it.second.end()) {
            for(auto &it_inner : it.second) {
                double log_like = (log(double(it_inner.second)
                                       / double(num_posts)));
                cout << "  " << it.first << ":" << it_inner.first
                << ", count = " << it_inner.second
                << ", log-likelihood = " << log_like << endl;
                //++it_inner;
            }
           // ++it;
        }
    }
    /*
    void num_of_unique_words(string &datum, const string &label) {
        istringstream iss(datum);
        set<string> words = unique_words(datum);
        ++current_length;
        while (iss >> datum) {
            //cout << datum << endl;
            for (int i = 0; i <= current_length; ++i) {
                auto it =
                find_if(count_unique_words.begin(),
                        count_unique_words.end(),
                        [&datum](const pair<string, int>&p)
                        {return p.first == datum;});
                if (it == count_unique_words.end() ||
                    count_unique_words.size() == 0) {
                    count_unique_words.insert(make_pair(datum, 0));
                }
            }
        }
        //set<string>::iterator it2 = words.begin();
        for (set<string>::iterator it2 = words.begin(); it2
             != words.end(); ++it2) {
            auto it = count_unique_words.begin();
            while (it != count_unique_words.end()) {
                if (it->first == *it2) {
                    it->second += 1;
                }
                ++it;
            }
        }
        set_word_label_occurences(words, label);
    }
    */
    void num_of_unique_words(string &datum, const string &label) {
        istringstream iss(datum);
        set<string> words = unique_words(datum);
        ++current_length;
        for (auto &it2 : words) {
            auto it = count_unique_words.find(it2);
            /*find_if(count_unique_words.begin(),
                    count_unique_words.end(),
                    [it2](const pair<string, int>&p)
                    {return p.first == it2;});*/
            if (it != count_unique_words.end()) {
                it->second += 1;
            }
            else {
                count_unique_words.insert(make_pair(datum, 0));
            }
        }
        set_word_label_occurences(words, label);
    }
    
    
    void set_word_label_occurences(set<string> &datum, const string &label) {
        for (auto &it : datum) {
            auto it_outer = word_label_occurences.find(label);
            /*auto it_outer = find_if(word_label_occurences.begin(),
                                    word_label_occurences.end(), [&label]
                                    (const pair<string, map<string, int>>&p)
                                    {return p.first == label;});*/
            if (it_outer != word_label_occurences.end()) {
                auto it_inner = it_outer->second.find(it);
                /*auto it_inner = find_if(it_outer->second.begin(),
                                        it_outer->second.end(),
                                        [&it](const pair<string, int>&p)
                                        {return p.first == it;});*/
                if (it_inner != it_outer->second.end()) {
                    ++word_label_occurences[label][it];
                }
                else {
                    word_label_occurences[label].insert(make_pair(it, 1));
                }
            }
            else {
                word_label_occurences[label].insert(make_pair(it, 1));
            }
        }
    }
    
    
    set<string> unique_words(const string &str) {
        istringstream source(str);
        set<string> words;
        string word = "";
        
        while (source >> word) {
            words.insert(word);
        }
        return words;
    }
    
    void num_labels(string &datum) {
        istringstream iss(datum);
        int current_length = -1;
        set<string> words = unique_words(datum);
        ++current_length;
        for (auto &it2 : words) {
            auto it = count_label.find(it2);
            /*find_if(count_label.begin(),
                    count_label.end(),
                    [it2](const pair<string, int>&p)
                    {return p.first == it2;});*/
            if (it != count_label.end()) {
                it->second += 1;
            }
            else {
                count_label.insert(make_pair(datum, 1));
            }
        }
    }
    
    void read_in_piazza(string input) {
        csvstream csvin(input);
        cout << "test data:" << endl;
        while (csvin >> piazza) {
            //each row read in will increment the number of posts
            for (auto &i : piazza) {
                const string &column_name = i.first;
                if (column_name == "tag") {
                    predicted = i.second;
                }
                if (column_name == "content") {
                    string datum = i.second;
                    find_highest_prob(datum);
                }
            }
        }
        cout << "performance: " << correct_prediction << " / "
        << number_read_in << " posts predicted correctly" << endl;
    }
    
    void find_highest_prob(string &datum) {
        set<string> words = unique_words(datum);
        double temp_probability = 0;
        double total = 0;
        string label = "";
        string final_label = "";
        int num_occurences = 0;
        for (auto &it : count_label) {
            total = 0;
            double log_prior = log(double(it.second)
                                   / double(number_of_posts));
            total += log_prior;
            label = it.first;
            num_occurences = it.second;
            for (auto &it_word : words) {
                auto it_label = word_label_occurences.find(label);
                auto it_inner = it_label->second.find(it_word);
                /*auto it_inner = find_if(it_label->second.begin(),
                                        it_label->second.end(),
                                        [it_word](const pair<string, int>&p)
                                        {return p.first == it_word;});*/
                if (it_inner != it_label->second.end()) {
                    total += log(double(it_inner->second)
                                 / double(num_occurences));
                }
                else {
                    total += not_in_data(it_word);
                }
            }
            if (temp_probability == 0) {
                if (total < temp_probability) {
                    temp_probability = total;
                    final_label = label;
                }
            }
            else {
                if (total > temp_probability) {
                    temp_probability = total;
                    final_label = label;
                }
            }
        }
        cout << "  correct = " << predicted  << ", predicted = "
        << final_label << ", log-probability score = "
        << temp_probability<< endl;
        cout << "  content = " << datum << endl << endl;
        ++number_read_in;
        if (predicted == final_label) {
            ++correct_prediction;
        }
    }
    
    
    
    double not_in_data(string word) {
        double total = 0;
        auto it_inner = find_if(count_unique_words.begin(),
                                count_unique_words.end(),
                                [word](const pair<string, int>&p)
                                {return p.first == word;});
        if (it_inner != count_unique_words.end()) {
            total = log(double(it_inner->second) / double(number_of_posts));
            return total;
        }
        total = log(double(1) / double(number_of_posts));
        return total;
    }
    
private:
    int number_of_posts = 0;
    map<string, int> count_unique_words;
    vector<pair<string, string>> row;
    int current_length = -1;
    map<string, int> count_label;
    map<string, map<string, int>> word_label_occurences;
    string label = "";
    vector<pair<string, string>> piazza;
    string predicted = "";
    int correct_prediction = 0;
    int number_read_in = 0;
};


int main(int argc, char *argv[]) {
    cout.precision(3);
    Classifier classifier;
    classifier.read_in_csv(argc, argv[1]);
    classifier.args(argc);
    classifier.read_in_piazza(argv[2]);
    return 0;
}
