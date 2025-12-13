# Base64 CLI Tool

Base64.hを使ったシンプルなコマンドラインツールです。

## ビルド方法

```bash
g++ -o base64tool main.cpp -std=c++11
```

## 使い方

### エンコード
```bash
./base64tool encode "Hello World"
```

### デコード
```bash
./base64tool decode "SGVsbG8gV29ybGQ="
```

## 例

```bash
# テキストをエンコード
$ ./base64tool encode "こんにちは"
エンコード結果: 44GT44KT44Gr44Gh44Gv

# Base64をデコード
$ ./base64tool decode "44GT44KT44Gr44Gh44Gv"
デコード結果: こんにちは
```
