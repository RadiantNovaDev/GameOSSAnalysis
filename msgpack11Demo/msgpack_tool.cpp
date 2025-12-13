#include "../msgpack11/msgpack11.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <cstdint>
#include <cctype>

using namespace msgpack11;

void print_usage(const char* program_name) {
    std::cerr << "Usage:" << std::endl;
    std::cerr << "  " << program_name << " json2msgpack <input.json> <output.msgpack>   - Convert JSON to MsgPack" << std::endl;
    std::cerr << "  " << program_name << " msgpack2json <input.msgpack> <output.json>   - Convert MsgPack to JSON" << std::endl;
    std::cerr << "  " << program_name << " read <input.msgpack>                         - Read and display MsgPack file" << std::endl;
    std::cerr << "  " << program_name << " validate <input.msgpack>                     - Validate MsgPack file" << std::endl;
}

// ファイルを読み込む
bool read_file(const std::string& filename, std::string& content) {
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs.is_open()) {
        std::cerr << "Cannot open file: " << filename << std::endl;
        return false;
    }
    
    std::stringstream buffer;
    buffer << ifs.rdbuf();
    content = buffer.str();
    
    return true;
}

// ファイルに書き込む
bool write_file(const std::string& filename, const std::string& content) {
    std::ofstream ofs(filename, std::ios::binary);
    if (!ofs.is_open()) {
        std::cerr << "Cannot open file: " << filename << std::endl;
        return false;
    }
    
    ofs << content;
    return true;
}

// JSONからMsgPackオブジェクトを作成（簡易パーサー）
MsgPack parse_json_simple(const std::string& json_str) {
    std::string trimmed = json_str;
    // 前後の空白を削除
    size_t start = trimmed.find_first_not_of(" \t\n\r");
    size_t end = trimmed.find_last_not_of(" \t\n\r");
    if (start != std::string::npos && end != std::string::npos) {
        trimmed = trimmed.substr(start, end - start + 1);
    }
    
    // nullの場合
    if (trimmed == "null") {
        return MsgPack();
    }
    
    // boolの場合
    if (trimmed == "true") {
        return MsgPack(true);
    }
    if (trimmed == "false") {
        return MsgPack(false);
    }
    
    // 数値の場合（簡易判定）
    if (!trimmed.empty() && (isdigit(trimmed[0]) || trimmed[0] == '-')) {
        if (trimmed.find('.') != std::string::npos) {
            return MsgPack(std::stod(trimmed));
        } else {
            return MsgPack(static_cast<int64_t>(std::stoll(trimmed)));
        }
    }
    
    // 文字列の場合
    if (trimmed[0] == '"' && trimmed[trimmed.length()-1] == '"') {
        return MsgPack(trimmed.substr(1, trimmed.length() - 2));
    }
    
    // 配列の場合
    if (trimmed[0] == '[' && trimmed[trimmed.length()-1] == ']') {
        MsgPack::array arr;
        std::string content = trimmed.substr(1, trimmed.length() - 2);
        
        // 簡易な配列パース（ネスト未対応）
        size_t pos = 0;
        std::string item;
        int depth = 0;
        bool in_string = false;
        
        for (size_t i = 0; i < content.length(); ++i) {
            char c = content[i];
            
            if (c == '"' && (i == 0 || content[i-1] != '\\')) {
                in_string = !in_string;
            }
            
            if (!in_string) {
                if (c == '[' || c == '{') depth++;
                if (c == ']' || c == '}') depth--;
                
                if (c == ',' && depth == 0) {
                    if (!item.empty()) {
                        arr.push_back(parse_json_simple(item));
                        item.clear();
                    }
                    continue;
                }
            }
            
            item += c;
        }
        
        if (!item.empty()) {
            // 前後の空白を削除
            size_t s = item.find_first_not_of(" \t\n\r");
            size_t e = item.find_last_not_of(" \t\n\r");
            if (s != std::string::npos && e != std::string::npos) {
                item = item.substr(s, e - s + 1);
            }
            if (!item.empty()) {
                arr.push_back(parse_json_simple(item));
            }
        }
        
        return MsgPack(arr);
    }
    
    // オブジェクトの場合
    if (trimmed[0] == '{' && trimmed[trimmed.length()-1] == '}') {
        MsgPack::object obj;
        std::string content = trimmed.substr(1, trimmed.length() - 2);
        
        // 簡易なオブジェクトパース
        size_t pos = 0;
        std::string item;
        int depth = 0;
        bool in_string = false;
        
        for (size_t i = 0; i < content.length(); ++i) {
            char c = content[i];
            
            if (c == '"' && (i == 0 || content[i-1] != '\\')) {
                in_string = !in_string;
            }
            
            if (!in_string) {
                if (c == '[' || c == '{') depth++;
                if (c == ']' || c == '}') depth--;
                
                if (c == ',' && depth == 0) {
                    if (!item.empty()) {
                        // キーと値を分離
                        size_t colon_pos = item.find(':');
                        if (colon_pos != std::string::npos) {
                            std::string key = item.substr(0, colon_pos);
                            std::string value = item.substr(colon_pos + 1);
                            
                            MsgPack key_obj = parse_json_simple(key);
                            MsgPack value_obj = parse_json_simple(value);
                            
                            obj[key_obj] = value_obj;
                        }
                        item.clear();
                    }
                    continue;
                }
            }
            
            item += c;
        }
        
        if (!item.empty()) {
            // 前後の空白を削除
            size_t s = item.find_first_not_of(" \t\n\r");
            size_t e = item.find_last_not_of(" \t\n\r");
            if (s != std::string::npos && e != std::string::npos) {
                item = item.substr(s, e - s + 1);
            }
            
            // キーと値を分離
            size_t colon_pos = item.find(':');
            if (colon_pos != std::string::npos) {
                std::string key = item.substr(0, colon_pos);
                std::string value = item.substr(colon_pos + 1);
                
                MsgPack key_obj = parse_json_simple(key);
                MsgPack value_obj = parse_json_simple(value);
                
                obj[key_obj] = value_obj;
            }
        }
        
        return MsgPack(obj);
    }
    
    return MsgPack();
}

// MsgPackをJSON形式の文字列に変換
std::string msgpack_to_json(const MsgPack& msg, int indent_level = 0) {
    std::stringstream ss;
    std::string indent(indent_level * 2, ' ');
    std::string next_indent((indent_level + 1) * 2, ' ');
    
    if (msg.is_null()) {
        ss << "null";
    } else if (msg.is_bool()) {
        ss << (msg.bool_value() ? "true" : "false");
    } else if (msg.is_float32() || msg.is_float64()) {
        ss << msg.float64_value();
    } else if (msg.is_int()) {
        ss << msg.int_value();
    } else if (msg.is_string()) {
        ss << "\"" << msg.string_value() << "\"";
    } else if (msg.is_array()) {
        ss << "[\n";
        const MsgPack::array& arr = msg.array_items();
        for (size_t i = 0; i < arr.size(); ++i) {
            ss << next_indent << msgpack_to_json(arr[i], indent_level + 1);
            if (i < arr.size() - 1) {
                ss << ",";
            }
            ss << "\n";
        }
        ss << indent << "]";
    } else if (msg.is_object()) {
        ss << "{\n";
        const MsgPack::object& obj = msg.object_items();
        size_t count = 0;
        for (const auto& pair : obj) {
            ss << next_indent << msgpack_to_json(pair.first, indent_level + 1) 
               << ": " << msgpack_to_json(pair.second, indent_level + 1);
            if (count < obj.size() - 1) {
                ss << ",";
            }
            ss << "\n";
            count++;
        }
        ss << indent << "}";
    } else if (msg.is_binary()) {
        ss << "[";
        const MsgPack::binary& bin = msg.binary_items();
        for (size_t i = 0; i < bin.size(); ++i) {
            ss << static_cast<int>(bin[i]);
            if (i < bin.size() - 1) {
                ss << ", ";
            }
        }
        ss << "]";
    } else {
        ss << "null";
    }
    
    return ss.str();
}

// json2msgpack コマンド
int cmd_json2msgpack(const char* input_file, const char* output_file) {
    std::string json_content;
    if (!read_file(input_file, json_content)) {
        return 1;
    }
    
    MsgPack msg = parse_json_simple(json_content);
    std::string msgpack_data = msg.dump();
    
    if (!write_file(output_file, msgpack_data)) {
        return 1;
    }
    
    std::cout << "Converted JSON to MsgPack and saved to " << output_file << std::endl;
    std::cout << "Original size: " << json_content.length() << " bytes" << std::endl;
    std::cout << "MsgPack size: " << msgpack_data.length() << " bytes" << std::endl;
    
    return 0;
}

// msgpack2json コマンド
int cmd_msgpack2json(const char* input_file, const char* output_file) {
    std::string msgpack_data;
    if (!read_file(input_file, msgpack_data)) {
        return 1;
    }
    
    std::string err;
    MsgPack msg = MsgPack::parse(msgpack_data, err);
    
    if (!err.empty()) {
        std::cerr << "MsgPack parse error: " << err << std::endl;
        return 1;
    }
    
    std::string json_str = msgpack_to_json(msg, 0) + "\n";
    
    if (!write_file(output_file, json_str)) {
        return 1;
    }
    
    std::cout << "Converted MsgPack to JSON and saved to " << output_file << std::endl;
    std::cout << "MsgPack size: " << msgpack_data.length() << " bytes" << std::endl;
    std::cout << "JSON size: " << json_str.length() << " bytes" << std::endl;
    
    return 0;
}

// read コマンド
int cmd_read(const char* input_file) {
    std::string msgpack_data;
    if (!read_file(input_file, msgpack_data)) {
        return 1;
    }
    
    std::string err;
    MsgPack msg = MsgPack::parse(msgpack_data, err);
    
    if (!err.empty()) {
        std::cerr << "MsgPack parse error: " << err << std::endl;
        return 1;
    }
    
    std::cout << "=== MsgPack content (displayed as JSON) ===" << std::endl;
    std::cout << msgpack_to_json(msg, 0) << std::endl;
    
    return 0;
}

// validate コマンド
int cmd_validate(const char* input_file) {
    std::string msgpack_data;
    if (!read_file(input_file, msgpack_data)) {
        return 1;
    }
    
    std::string err;
    MsgPack msg = MsgPack::parse(msgpack_data, err);
    
    if (!err.empty()) {
        std::cerr << "Invalid MsgPack file: " << err << std::endl;
        return 1;
    }
    
    std::cout << "Valid MsgPack file" << std::endl;
    std::cout << "File size: " << msgpack_data.length() << " bytes" << std::endl;
    
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }
    
    std::string command = argv[1];
    
    if (command == "json2msgpack") {
        if (argc != 4) {
            std::cerr << "Error: json2msgpack requires 2 filenames" << std::endl;
            print_usage(argv[0]);
            return 1;
        }
        return cmd_json2msgpack(argv[2], argv[3]);
    }
    else if (command == "msgpack2json") {
        if (argc != 4) {
            std::cerr << "Error: msgpack2json requires 2 filenames" << std::endl;
            print_usage(argv[0]);
            return 1;
        }
        return cmd_msgpack2json(argv[2], argv[3]);
    }
    else if (command == "read") {
        if (argc != 3) {
            std::cerr << "Error: read requires 1 filename" << std::endl;
            print_usage(argv[0]);
            return 1;
        }
        return cmd_read(argv[2]);
    }
    else if (command == "validate") {
        if (argc != 3) {
            std::cerr << "Error: validate requires 1 filename" << std::endl;
            print_usage(argv[0]);
            return 1;
        }
        return cmd_validate(argv[2]);
    }
    else {
        std::cerr << "Error: Unknown command: " << command << std::endl;
        print_usage(argv[0]);
        return 1;
    }
    
    return 0;
}
