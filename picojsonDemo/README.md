# PicoJSON デモツール

PicoJSONライブラリを使用したJSONファイル操作CLIツール

## ビルド方法

```bash
cd picojsonDemo
g++ -o json_tool json_tool.cpp -I.. -std=c++11
```

または、Makefileを使用:

```bash
cd picojsonDemo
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

### array_sample.json
```json
[
  {"id": 1, "name": "Alice"},
  {"id": 2, "name": "Bob"},
  {"id": 3, "name": "Charlie"}
]
```

## 機能

- ✅ JSONファイルの読み込み
- ✅ JSONファイルの書き込み
- ✅ JSON整形（pretty print）
- ✅ JSONオブジェクトからのキー取得
- ✅ JSON妥当性検証
- ✅ 日本語対応

## 技術詳細

- **ライブラリ**: PicoJSON (header-only)
- **言語**: C++11
- **依存関係**: 標準C++ライブラリのみ
