# Game OSS Analysis - Demo Applications

このリポジトリは、とあるゲームソフトの権利表記画面で確認できたOSSライブラリを調査し、実際に動作するサンプルを学習目的で作成したものです。

## 前提条件

このリポジトリのDemoアプリケーションをビルド・実行するには、以下のOSSライブラリをリポジトリ直下に配置する必要があります：

- **QR-Code-generator** - [https://github.com/nayuki/QR-Code-generator](https://github.com/nayuki/QR-Code-generator)
  - `QR-Code-generator/` ディレクトリとして配置
- **msgpack11** - [https://github.com/ar90n/msgpack11](https://github.com/ar90n/msgpack11)
  - `msgpack11/` ディレクトリとして配置
- **picojson** - [https://github.com/kazuho/picojson](https://github.com/kazuho/picojson)
  - `picojson/` ディレクトリとして配置
- **json11** - [https://github.com/dropbox/json11](https://github.com/dropbox/json11)
  - `json11/` ディレクトリとして配置

## Demo アプリケーション

### 1. Base64 CLI Tool

Base64.h ([MIT License](https://gist.github.com/tomykaira/f0fd86b6c73063283afe550bc5d77594)) を使用したBase64エンコード/デコードツール。

**機能:**
- テキストのBase64エンコード
- Base64文字列のデコード
- シンプルなコマンドラインインターフェース

**使用例:**
```bash
cd Base64
make
./base64tool encode "Hello World"
./base64tool decode "SGVsbG8gV29ybGQ="
```

### 2. QR Code Generator

QR-Code-generator ライブラリを使用したQRコード生成ツール。

**機能:**
- テキストからQRコード生成
- PNG画像出力またはASCIIアート表示
- エラー訂正レベルの選択
- カスタマイズ可能な出力オプション

**使用例:**
```bash
cd QRdemo
make
./qrgen "Hello, World!"
./qrgen -p -o myqr.png "https://example.com"
```

### 3. json11 Demo Tool

json11 ライブラリを使用したJSON操作CLIツール。

**機能:**
- JSONファイルの読み込みと表示
- 標準入力からのJSON読み込み
- JSONファイルの整形

**使用例:**
```bash
cd json11Demo
make
./json_tool read sample.json
./json_tool format input.json output.json
```

### 4. msgpack11 Demo Tool

msgpack11 ライブラリを使用したJSONとMessagePackの相互変換ツール。

**機能:**
- JSONからMessagePackへの変換
- MessagePackからJSONへの変換
- MessagePackファイルの読み込みと表示
- ファイル妥当性の検証

**使用例:**
```bash
cd msgpack11Demo
make
./msgpack_tool json2msgpack sample.json sample.msgpack
./msgpack_tool msgpack2json sample.msgpack output.json
```

### 5. picojson Demo Tool

picojson ライブラリを使用したJSON操作CLIツール。

**機能:**
- JSONファイルの読み込みと表示
- 標準入力からのJSON読み込み
- JSONファイルの整形

**使用例:**
```bash
cd picojsonDemo
make
./json_tool read sample.json
./json_tool format input.json output.json
```

## ライセンス

各Demoアプリケーションは学習目的で作成されたものです。使用しているOSSライブラリのライセンスについては、各プロジェクトのライセンス表記を参照してください。

- **Base64.h**: MIT License
- **QR-Code-generator**: MIT License
- **msgpack11**: Apache License 2.0
- **picojson**: BSD License
- **json11**: MIT License
