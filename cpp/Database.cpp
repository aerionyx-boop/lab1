#include "Database.hpp"
#include "json.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <unistd.h>

using Json = nlohmann::json;

void Database::saveToFile(const string &filename) {
    Json data = Json::object();
    for (const auto &[name, array] : arrays) {
        auto &values = data["array"][name] = Json::array();
        for (int i = 0; i < array.length(); ++i) {
            values.push_back(array.get(i));
        }
    }
    for (const auto &[name, list] : fLists) {
        data["forward_list"][name] = list.getData();
    }
    for (const auto &[name, list] : dLists) {
        data["doubly_list"][name] = list.getData();
    }
    for (const auto &[name, stack] : stacks) {
        auto &values = data["stack"][name] = Json::array();
        for (int i = 0; i < stack.length(); ++i) {
            values.push_back(stack.get(i));
        }
    }
    for (const auto &[name, queue] : queues) {
        data["queue"][name] = queue.getData();
    }
    for (const auto &[name, tree] : trees) {
        data["tree"][name] = tree.getData();
    }

    string temporary = filename + ".tmp.XXXXXX";
    int descriptor = mkstemp(temporary.data());
    check(descriptor >= 0, "cannot create temporary file");
    close(descriptor);
    try {
        ofstream output(temporary);
        output << data.dump(4) << '\n';
        output.close();
        check(bool(output), "cannot save data");
        std::filesystem::rename(temporary, filename);
    } catch (...) {
        std::error_code error;
        std::filesystem::remove(temporary, error);
        throw;
    }
}

void Database::loadFromFile(const string &filename) {
    ifstream input(filename);
    if (!input) {
        check(!std::filesystem::exists(filename), "cannot read file");
        return;
    }
    auto data = Json::parse(input);
    check(data.is_object(), "invalid JSON database");

    const map<string, string> legacyGroups{{"M", "array"},       {"F", "forward_list"},
                                           {"L", "doubly_list"}, {"S", "stack"},
                                           {"Q", "queue"},       {"T", "tree"}};

    auto loadValues = [&](const string &group, const string &name, const Json &values) {
        check(values.is_array() || values.is_null(), "invalid container values");
        if (group == "tree") {
            vector<string> keys;
            for (const auto &value : values) {
                if (value.is_number_integer()) {
                    keys.push_back(value.dump());
                } else {
                    keys.push_back(value.get<string>());
                }
            }
            trees[name].setData(keys);
            return;
        }
        auto elements = values.is_null() ? V{} : values.get<V>();
        if (group == "array") {
            arrays[name].set_from_array(elements.data(), elements.size());
        } else if (group == "forward_list") {
            fLists[name].setData(elements);
        } else if (group == "doubly_list") {
            dLists[name].setData(elements);
        } else if (group == "stack") {
            stacks[name].set_from_array(elements.data(), elements.size());
        } else if (group == "queue") {
            for (const auto &value : elements) {
                queues[name].push(value);
            }
        } else {
            throw runtime_error("unknown container type");
        }
    };

    for (const auto &[group, containers] : data.items()) {
        check(containers.is_object(), "invalid container group");
        if (containers.contains("type") && containers["type"].is_string() &&
            containers.contains("values")) {
            loadValues(legacyGroups.at(containers["type"].get<string>()), group,
                       containers["values"]);
            continue;
        }
        for (const auto &[name, values] : containers.items()) {
            loadValues(group, name, values);
        }
    }
}
