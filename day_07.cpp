#include <bits/stdc++.h>
#include <z3++.h>
using namespace std;
using namespace z3;

vector<vector<string>> str_info;
vector<vector<double>> dbl_info;
vector<string> ordered_str;
map<string, int> str_idx;

void extract(string p) {
    if (p.find("is at") != string::npos) {
        string obj = p.substr(0, p.find("is at") - 1);
        double coord1 = stoi(p.substr(p.find("is at") + 6, p.find(",") - (p.find("is at") + 6)));
        double coord2 = stoi(p.substr(p.find(",") + 1, p.length() - (p.find(",") + 1)));
        str_info.push_back({obj});
        dbl_info.push_back({coord1, coord2});
    }
    else if (p.find("is between") != string::npos) {
        string obj = p.substr(0, p.find("is between") - 1);
        string between1 = p.substr(p.find("is between") + 11, p.find(" and") - (p.find("is between") + 11));
        string between2 = p.substr(p.find(" and") + 5, p.length() - (p.find(" and") + 5));
        str_info.push_back({between1, obj, between2});
        dbl_info.push_back({});
    }
    else { // from
        string obj = p.substr(0, p.find("is") - 1);
        string from_loc = p.substr(p.find("from") + 5, p.length() - (p.find("from") + 5));
        double delta_1 = stod(p.substr(p.find("is") + 3, p.find(",")));
        double delta_2 = stod(p.substr(p.find(",") + 1, p.find(" from")));
        str_info.push_back({from_loc, obj});
        dbl_info.push_back({delta_1, delta_2});
    }
}

int main() {
    // ios::sync_with_stdio(false);
    // cin.tie(0);

    vector<string> full_input;
    string take_input;
    while (getline(cin, take_input)) full_input.push_back(take_input);
    for (string ln : full_input) extract(ln);
    int fi = full_input.size();

    for (int i = 0; i < fi; i++) {
        for (string st : str_info[i]) {
            str_idx[st] = 0;
        }
    }
    int cnt = 0;
    for (auto &p : str_idx) {
        ordered_str.push_back(p.first);
        p.second = cnt++;
    }

    config cfg;
    cfg.set("auto_config", true);
    context c(cfg);
    solver s(c);

    // add variables
    vector<expr> variable_list;
    for (int i = 0; i < ordered_str.size(); i++) {
        variable_list.push_back(c.real_const((ordered_str[i] + "_x").c_str())); // x coords
    }
    for (int i = 0; i < ordered_str.size(); i++) {
        variable_list.push_back(c.real_const((ordered_str[i] + "_y").c_str())); // y coords
    }

    // add conditions
    for (int i = 0; i < fi; i++) {
        if (dbl_info[i].size() == 0) {
            s.add(
                variable_list[str_idx[str_info[i][0]]] 
                - 2 * variable_list[str_idx[str_info[i][1]]] 
                + variable_list[str_idx[str_info[i][2]]] == 0
            );
            s.add(
                variable_list[str_idx[str_info[i][0]] + variable_list.size() / 2] 
                - 2 * variable_list[str_idx[str_info[i][1]] + variable_list.size() / 2] 
                + variable_list[str_idx[str_info[i][2]] + variable_list.size() / 2] == 0
            );
        }
        else {
            if (str_info[i].size() == 1) {
                s.add(variable_list[str_idx[str_info[i][0]]] == c.real_val((int)(dbl_info[i][0])));
                s.add(variable_list[str_idx[str_info[i][0]] + variable_list.size() / 2] == c.real_val((int)(dbl_info[i][1])));
            }
            else {
                s.add(
                    variable_list[str_idx[str_info[i][0]]] + c.real_val((int)(dbl_info[i][0]))
                    == variable_list[str_idx[str_info[i][1]]]
                );
                s.add(
                    variable_list[str_idx[str_info[i][0]] + variable_list.size() / 2] + c.real_val((int)(dbl_info[i][1]))
                    == variable_list[str_idx[str_info[i][1]] + variable_list.size() / 2]
                );
            }
        }
    }

    // print final model
    s.check();
    model m = s.get_model();
    cout << m.eval(variable_list[str_idx["SHOVEL"]], true) << ",";
    cout << m.eval(variable_list[str_idx["SHOVEL"] + variable_list.size() / 2], true) << endl;
    cout << m.eval(variable_list[str_idx["X"]], true) << ",";
    cout << m.eval(variable_list[str_idx["X"] + variable_list.size() / 2], true) << endl;

    return 0;
}
