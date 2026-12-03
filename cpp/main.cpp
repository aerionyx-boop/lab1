#include "Database.hpp"
#include <iostream>
#include <sstream>
#include <vector>
#include <stdexcept>

using namespace std;

vector<string> tokenize(const string &s) {
    vector<string> tokens;
    stringstream ss(s);
    string t;
    while (ss >> t) {
        tokens.push_back(t);
    }
    return tokens;
}

int main(int argc, char *argv[]) {
    string filename = "data.json";
    string query;
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) {
            filename = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            query = argv[++i];
        }
    }

    if (query.empty()) {
        return 0;
    }

    auto tokens = tokenize(query);
    if (tokens.empty()) {
        return 0;
    }

    string cmd = tokens[0];
    string name = tokens.size() > 1 ? tokens[1] : "";
    string val = tokens.size() > 2 ? tokens[2] : "";
    string val2 = tokens.size() > 3 ? tokens[3] : "";

    try {
        Database db;
        db.loadFromFile(filename);
        if (name.empty()) {
            throw runtime_error("container name required");
        }
        auto index = [](const string &text) {
            size_t end = 0;
            int value = stoi(text, &end);
            if (value < 0 || end != text.size()) {
                throw out_of_range("Invalid index");
            }
            return value;
        };
        if (cmd == "PRINT") {
            bool found = false;
            if (db.arrays.count(name)) {
                cout << name << ": ";
                db.arrays[name].print();
                cout << "\n";
                found = true;
            }
            if (db.fLists.count(name)) {
                cout << name << ": ";
                db.fLists[name].print();
                cout << "\n";
                found = true;
            }
            if (db.dLists.count(name)) {
                cout << name << ": ";
                db.dLists[name].print();
                cout << "\n";
                found = true;
            }
            if (db.stacks.count(name)) {
                cout << name << ": ";
                db.stacks[name].print();
                cout << "\n";
                found = true;
            }
            if (db.queues.count(name)) {
                cout << name << ": ";
                db.queues[name].print();
                cout << "\n";
                found = true;
            }
            if (db.trees.count(name)) {
                cout << "Tree '" << name << "':\n";
                db.trees[name].printTree();
                cout << "\n";
                found = true;
            }
            if (!found) {
                throw runtime_error("Container not found");
            }
        } else if (cmd == "MPUSH") {
            db.arrays[name].push_back(val);
            db.saveToFile(filename);
        } else if (cmd == "MINSERT") {
            db.arrays[name].insert_at(index(val), val2);
            db.saveToFile(filename);
        } else if (cmd == "MGET") {
            cout << db.arrays[name].get(index(val)) << "\n";
        } else if (cmd == "MUPDATE") {
            db.arrays[name].update_at(index(val), val2);
            db.saveToFile(filename);
        } else if (cmd == "MDEL_AT") {
            db.arrays[name].remove_at(index(val));
            db.saveToFile(filename);
        } else if (cmd == "MDEL_VALUE") {
            db.arrays[name].remove_by_value(val);
            db.saveToFile(filename);
        } else if (cmd == "MLEN") {
            cout << db.arrays[name].length() << "\n";
        }

        else if (cmd == "FPUSH_FRONT") {
            db.fLists[name].push_front(val);
            db.saveToFile(filename);
        } else if (cmd == "FPUSH_BACK") {
            db.fLists[name].push_back(val);
            db.saveToFile(filename);
        } else if (cmd == "FINSERT_BEFORE_AT" || cmd == "FINSERT_AFTER_AT") {
            auto &list = db.fLists.at(name);
            int position = index(val);
            if (position >= list.getSize() || tokens.size() != 4) {
                throw out_of_range("Invalid insertion");
            }
            list.insert_at(position + (cmd == "FINSERT_AFTER_AT"), val2);
            db.saveToFile(filename);
        } else if (cmd == "FDEL_AT") {
            db.fLists.at(name).remove_at(index(val));
            db.saveToFile(filename);
        } else if (cmd == "FINSERT_BEFORE_VAL") {
            db.fLists[name].insert_before_value(val, val2);
            db.saveToFile(filename);
        } else if (cmd == "FINSERT_AFTER_VAL") {
            db.fLists[name].insert_after_value(val, val2);
            db.saveToFile(filename);
        } else if (cmd == "FPOP_FRONT") {
            db.fLists[name].pop_front();
            db.saveToFile(filename);
        } else if (cmd == "FPOP_BACK") {
            db.fLists[name].pop_back();
            db.saveToFile(filename);
        } else if (cmd == "FDEL_VALUE") {
            db.fLists[name].remove_by_value(val);
            db.saveToFile(filename);
        } else if (cmd == "FDEL_ALL") {
            db.fLists[name].remove_all_by_value(val);
            db.saveToFile(filename);
        } else if (cmd == "FDEL_BEFORE") {
            db.fLists[name].remove_before_value(val);
            db.saveToFile(filename);
        } else if (cmd == "FDEL_AFTER") {
            db.fLists[name].remove_after_value(val);
            db.saveToFile(filename);
        } else if (cmd == "FGET") {
            cout << (db.fLists[name].find(val) ? "TRUE" : "FALSE") << "\n";
        }

        else if (cmd == "LPUSH_FRONT") {
            db.dLists[name].push_front(val);
            db.saveToFile(filename);
        } else if (cmd == "LPUSH_BACK") {
            db.dLists[name].push_back(val);
            db.saveToFile(filename);
        } else if (cmd == "LINSERT_BEFORE_AT" || cmd == "LINSERT_AFTER_AT") {
            auto &list = db.dLists.at(name);
            int position = index(val);
            if (position >= list.getSize() || tokens.size() != 4) {
                throw out_of_range("Invalid insertion");
            }
            list.insert_at(position + (cmd == "LINSERT_AFTER_AT"), val2);
            db.saveToFile(filename);
        } else if (cmd == "LDEL_AT") {
            db.dLists.at(name).remove_at(index(val));
            db.saveToFile(filename);
        } else if (cmd == "LINSERT_BEFORE_VAL") {
            db.dLists[name].insert_before_value(val, val2);
            db.saveToFile(filename);
        } else if (cmd == "LINSERT_AFTER_VAL") {
            db.dLists[name].insert_after_value(val, val2);
            db.saveToFile(filename);
        } else if (cmd == "LPOP_FRONT") {
            db.dLists[name].pop_front();
            db.saveToFile(filename);
        } else if (cmd == "LPOP_BACK") {
            db.dLists[name].pop_back();
            db.saveToFile(filename);
        } else if (cmd == "LDEL_VALUE") {
            db.dLists[name].remove_by_value(val);
            db.saveToFile(filename);
        } else if (cmd == "LDEL_ALL") {
            db.dLists[name].remove_all_by_value(val);
            db.saveToFile(filename);
        } else if (cmd == "LDEL_BEFORE") {
            db.dLists[name].remove_before_value(val);
            db.saveToFile(filename);
        } else if (cmd == "LDEL_AFTER") {
            db.dLists[name].remove_after_value(val);
            db.saveToFile(filename);
        } else if (cmd == "LGET") {
            cout << (db.dLists[name].find(val) ? "TRUE" : "FALSE") << "\n";
        }

        else if (cmd == "SPUSH") {
            db.stacks[name].push(val);
            db.saveToFile(filename);
        } else if (cmd == "SPOP") {
            cout << db.stacks[name].pop() << "\n";
            db.saveToFile(filename);
        } else if (cmd == "QPUSH") {
            db.queues[name].push(val);
            db.saveToFile(filename);
        } else if (cmd == "QPOP") {
            cout << db.queues[name].pop() << "\n";
            db.saveToFile(filename);
        } else if (cmd == "TCREATE") {
            if (!db.trees.try_emplace(name).second) {
                throw runtime_error("Tree already exists");
            }
            db.saveToFile(filename);
        } else if (cmd == "TINSERT") {
            if (val.empty()) {
                throw runtime_error("Tree value required");
            }
            db.trees[name].insert(val);
            db.saveToFile(filename);
        } else if (cmd == "TGET" || cmd == "ISMEMBER") {
            if (val.empty()) {
                throw runtime_error("Tree value required");
            }
            cout << (db.trees.at(name).find(val) ? "TRUE" : "FALSE") << '\n';
        } else if (cmd == "TCOMPLETE") {
            cout << (db.trees.at(name).isComplete() ? "TRUE" : "FALSE") << '\n';
        } else if (cmd == "TSHOW") {
            db.trees.at(name).printTree();
        } else if (cmd == "TBFS" || cmd == "TIN" || cmd == "TPRE" || cmd == "TPOST") {
            auto values = db.trees.at(name).traversal(cmd.substr(1));
            for (size_t i = 0; i < values.size(); ++i) {
                cout << (i ? " " : "") << values[i];
            }
            cout << '\n';
        } else {
            throw runtime_error("Unknown command");
        }

    } catch (exception &e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
