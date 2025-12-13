#include "../json11/json11.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace json11;

void print_usage(const char* program_name) {
    std::cerr << "Usage:" << std::endl;
    std::cerr << "  " << program_name << " read <input.json>              - Read and display JSON file" << std::endl;
    std::cerr << "  " << program_name << " write <output.json>            - Read JSON from stdin and write to file" << std::endl;
    std::cerr << "  " << program_name << " format <input.json> <output.json> - Format JSON file and save to another file" << std::endl;
    std::cerr << "  " << program_name << " get <input.json> <key>        - Get value for specified key from JSON object" << std::endl;
    std::cerr << "  " << program_name << " validate <input.json>         - Validate JSON file" << std::endl;
}

// Read JSON file
bool read_json_file(const std::string& filename, Json& json, std::string& err) {
    std::ifstream ifs(filename.c_str());
    if (!ifs.is_open()) {
        err = "Cannot open file: " + filename;
        return false;
    }
    
    std::stringstream buffer;
    buffer << ifs.rdbuf();
    std::string content = buffer.str();
    
    json = Json::parse(content, err);
    
    if (!err.empty()) {
        return false;
    }
    
    return true;
}

// Write JSON file
bool write_json_file(const std::string& filename, const Json& json) {
    std::ofstream ofs(filename.c_str());
    if (!ofs.is_open()) {
        std::cerr << "Cannot open file: " << filename << std::endl;
        return false;
    }
    
    ofs << json.dump() << std::endl;
    return true;
}

// read command: Read and display JSON file
int cmd_read(const char* input_file) {
    Json json;
    std::string err;
    
    if (!read_json_file(input_file, json, err)) {
        std::cerr << "Error: " << err << std::endl;
        return 1;
    }
    
    std::cout << "=== JSON Content ===" << std::endl;
    std::cout << json.dump() << std::endl;
    
    return 0;
}

// write command: Read JSON from stdin and write to file
int cmd_write(const char* output_file) {
    std::stringstream buffer;
    buffer << std::cin.rdbuf();
    std::string content = buffer.str();
    
    std::string err;
    Json json = Json::parse(content, err);
    
    if (!err.empty()) {
        std::cerr << "JSON parse error: " << err << std::endl;
        return 1;
    }
    
    if (!write_json_file(output_file, json)) {
        return 1;
    }
    
    std::cout << "JSON written to " << output_file << std::endl;
    return 0;
}

// format command: Format JSON file and save to another file
int cmd_format(const char* input_file, const char* output_file) {
    Json json;
    std::string err;
    
    if (!read_json_file(input_file, json, err)) {
        std::cerr << "Error: " << err << std::endl;
        return 1;
    }
    
    if (!write_json_file(output_file, json)) {
        return 1;
    }
    
    std::cout << "JSON formatted and saved to " << output_file << std::endl;
    return 0;
}

// get command: Get value for specified key from JSON object
int cmd_get(const char* input_file, const char* key) {
    Json json;
    std::string err;
    
    if (!read_json_file(input_file, json, err)) {
        std::cerr << "Error: " << err << std::endl;
        return 1;
    }
    
    if (!json.is_object()) {
        std::cerr << "Error: Not a JSON object" << std::endl;
        return 1;
    }
    
    const Json& value = json[key];
    
    if (value.is_null()) {
        std::cerr << "Key '" << key << "' not found" << std::endl;
        return 1;
    }
    
    std::cout << value.dump() << std::endl;
    return 0;
}

// validate command: Validate JSON file
int cmd_validate(const char* input_file) {
    Json json;
    std::string err;
    
    if (!read_json_file(input_file, json, err)) {
        std::cerr << "Invalid JSON: " << err << std::endl;
        return 1;
    }
    
    std::cout << "Valid JSON file" << std::endl;
    
    // Display type information
    if (json.is_null()) {
        std::cout << "Type: null" << std::endl;
    } else if (json.is_bool()) {
        std::cout << "Type: boolean (" << (json.bool_value() ? "true" : "false") << ")" << std::endl;
    } else if (json.is_number()) {
        std::cout << "Type: number (" << json.number_value() << ")" << std::endl;
    } else if (json.is_string()) {
        std::cout << "Type: string" << std::endl;
    } else if (json.is_array()) {
        std::cout << "Type: array (elements: " << json.array_items().size() << ")" << std::endl;
    } else if (json.is_object()) {
        std::cout << "Type: object (keys: " << json.object_items().size() << ")" << std::endl;
    }
    
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }
    
    std::string command = argv[1];
    
    if (command == "read") {
        if (argc != 3) {
            print_usage(argv[0]);
            return 1;
        }
        return cmd_read(argv[2]);
        
    } else if (command == "write") {
        if (argc != 3) {
            print_usage(argv[0]);
            return 1;
        }
        return cmd_write(argv[2]);
        
    } else if (command == "format") {
        if (argc != 4) {
            print_usage(argv[0]);
            return 1;
        }
        return cmd_format(argv[2], argv[3]);
        
    } else if (command == "get") {
        if (argc != 4) {
            print_usage(argv[0]);
            return 1;
        }
        return cmd_get(argv[2], argv[3]);
        
    } else if (command == "validate") {
        if (argc != 3) {
            print_usage(argv[0]);
            return 1;
        }
        return cmd_validate(argv[2]);
        
    } else {
        std::cerr << "Unknown command: " << command << std::endl;
        print_usage(argv[0]);
        return 1;
    }
    
    return 0;
}
