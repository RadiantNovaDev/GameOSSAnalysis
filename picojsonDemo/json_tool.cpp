#include "../picojson/picojson.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>

void print_usage(const char* program_name) {
    std::cerr << "使い方:" << std::endl;
    std::cerr << "  " << program_name << " read <input.json>              - JSONファイルを読み込んで整形表示" << std::endl;
    std::cerr << "  " << program_name << " write <output.json>            - 標準入力からJSONを読み込んでファイルに書き込み" << std::endl;
    std::cerr << "  " << program_name << " format <input.json> <output.json> - JSONファイルを読み込んで整形して別ファイルに保存" << std::endl;
    std::cerr << "  " << program_name << " get <input.json> <key>        - JSONオブジェクトから指定したキーの値を取得" << std::endl;
    std::cerr << "  " << program_name << " validate <input.json>         - JSONファイルの妥当性を検証" << std::endl;
}

// JSONファイルを読み込む
bool read_json_file(const std::string& filename, picojson::value& v, std::string& err) {
    std::ifstream ifs(filename.c_str());
    if (!ifs.is_open()) {
        err = "ファイルを開けません: " + filename;
        return false;
    }
    
    ifs >> v;
    err = picojson::get_last_error();
    
    if (!err.empty()) {
        return false;
    }
    
    return true;
}

// JSONファイルに書き込む
bool write_json_file(const std::string& filename, const picojson::value& v) {
    std::ofstream ofs(filename.c_str());
    if (!ofs.is_open()) {
        std::cerr << "ファイルを開けません: " << filename << std::endl;
        return false;
    }
    
    ofs << v.serialize(true) << std::endl;
    return true;
}

// read コマンド: JSONファイルを読み込んで表示
int cmd_read(const char* input_file) {
    picojson::value v;
    std::string err;
    
    if (!read_json_file(input_file, v, err)) {
        std::cerr << "エラー: " << err << std::endl;
        return 1;
    }
    
    std::cout << "=== JSON内容 ===" << std::endl;
    std::cout << v.serialize(true) << std::endl;
    
    return 0;
}

// write コマンド: 標準入力からJSONを読み込んでファイルに書き込み
int cmd_write(const char* output_file) {
    picojson::value v;
    
    std::cin >> v;
    std::string err = picojson::get_last_error();
    
    if (!err.empty()) {
        std::cerr << "JSONパースエラー: " << err << std::endl;
        return 1;
    }
    
    if (!write_json_file(output_file, v)) {
        return 1;
    }
    
    std::cout << "JSONを " << output_file << " に書き込みました" << std::endl;
    return 0;
}

// format コマンド: JSONファイルを整形して別ファイルに保存
int cmd_format(const char* input_file, const char* output_file) {
    picojson::value v;
    std::string err;
    
    if (!read_json_file(input_file, v, err)) {
        std::cerr << "エラー: " << err << std::endl;
        return 1;
    }
    
    if (!write_json_file(output_file, v)) {
        return 1;
    }
    
    std::cout << "JSONを整形して " << output_file << " に保存しました" << std::endl;
    return 0;
}

// get コマンド: JSONオブジェクトから指定したキーの値を取得
int cmd_get(const char* input_file, const char* key) {
    picojson::value v;
    std::string err;
    
    if (!read_json_file(input_file, v, err)) {
        std::cerr << "エラー: " << err << std::endl;
        return 1;
    }
    
    if (!v.is<picojson::object>()) {
        std::cerr << "エラー: JSONオブジェクトではありません" << std::endl;
        return 1;
    }
    
    const picojson::object& obj = v.get<picojson::object>();
    picojson::object::const_iterator it = obj.find(key);
    
    if (it == obj.end()) {
        std::cerr << "キー '" << key << "' が見つかりません" << std::endl;
        return 1;
    }
    
    std::cout << it->second.serialize(true) << std::endl;
    return 0;
}

// validate コマンド: JSONファイルの妥当性を検証
int cmd_validate(const char* input_file) {
    picojson::value v;
    std::string err;
    
    if (!read_json_file(input_file, v, err)) {
        std::cerr << "無効なJSON: " << err << std::endl;
        return 1;
    }
    
    std::cout << "✓ 有効なJSONファイルです" << std::endl;
    
    // 型情報を表示
    if (v.is<picojson::null>()) {
        std::cout << "型: null" << std::endl;
    } else if (v.is<bool>()) {
        std::cout << "型: boolean (" << (v.get<bool>() ? "true" : "false") << ")" << std::endl;
    } else if (v.is<double>()) {
        std::cout << "型: number (" << v.get<double>() << ")" << std::endl;
    } else if (v.is<std::string>()) {
        std::cout << "型: string" << std::endl;
    } else if (v.is<picojson::array>()) {
        std::cout << "型: array (要素数: " << v.get<picojson::array>().size() << ")" << std::endl;
    } else if (v.is<picojson::object>()) {
        std::cout << "型: object (キー数: " << v.get<picojson::object>().size() << ")" << std::endl;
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
        std::cerr << "不明なコマンド: " << command << std::endl;
        print_usage(argv[0]);
        return 1;
    }
    
    return 0;
}
