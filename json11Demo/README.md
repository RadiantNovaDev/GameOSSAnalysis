# json11 デモツール

json11ライブラリを使用したJSONファイル操作CLIツール

## ビルド方法

```bash
cd json11Demo
g++ -o json_tool json_tool.cpp ../json11/json11.cpp -I.. -std=c++11
```

または、Makefileを使用:

```bash
cd json11Demo
make
```

## 使用方法

### 1. JSONファイルを読み込んで表示

```bash
./json_tool read input.json
```

JSONファイルを読み込んで整形して表示します。

### 2. 標準入力からJSONを読み込んでファイルに保存

```bash
echo '{"name":"太郎","age":25}' | ./json_tool write output.json
```

または

```bash
./json_tool write output.json
{"name":"太郎","age":25}
Ctrl+D
```

### 3. JSONファイルを整形

```bash
./json_tool format input.json output.json
```

JSONファイルを読み込んで整形し、別のファイルに保存します。

### 4. JSONオブジェクトから値を取得

```bash
./json_tool get data.json name
```

JSONオブジェクトから指定したキーの値を取得して表示します。

### 5. JSONファイルの妥当性を検証

```bash
./json_tool validate input.json
```

JSONファイルが正しいフォーマットかどうかを検証し、型情報を表示します。

## サンプルJSONファイル

### sample.json
```json
{
  "name": "山田太郎",
  "age": 30,
  "email": "yamada@example.com",
  "hobbies": ["読書", "プログラミング", "音楽"],
  "address": {
    "city": "東京",
    "zipcode": "100-0001"
  }
}
```

## 使用例

```bash
# サンプルファイルの読み込み
./json_tool read sample.json

# 妥当性の検証
./json_tool validate sample.json

# 特定のキーの値を取得
./json_tool get sample.json name

# JSON整形
./json_tool format sample.json output.json
```

## 機能

- ✅ JSONファイルの読み込み
- ✅ JSONファイルの書き込み
- ✅ JSON整形（pretty print）
- ✅ JSONオブジェクトからのキー取得
- ✅ JSON妥当性検証
- ✅ 日本語対応

## json11について

json11はDropboxが開発した軽量なC++11 JSONライブラリです。
- シンプルなAPI
- ヘッダーファイルとソースファイル1つずつの構成
- C++11の機能を活用
