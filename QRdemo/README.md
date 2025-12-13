# QR Code Generator - Command Line Tool

QR-Code-generatorライブラリを使用したコマンドラインQRコード生成ツール。

## 特徴

- コマンドライン引数でテキストを指定してQRコードを生成
- **PNG画像として出力、またはターミナルにアスキーアートで表示**
- PNG出力時のファイル名カスタマイズ可能
- 黒モジュールの表示文字をカスタマイズ可能（デフォルト: `[]`、■記号も使用可能）
- エラー訂正レベルをオプションで選択可能
- シンプルで使いやすいインターフェース

## ビルド方法

```bash
make
```

## 使用方法

### 基本的な使い方（ASCIIアート出力）

```bash
./qrgen "Hello, World!"
```

### PNG画像として出力

```bash
# デフォルトファイル名（qrcode.png）で出力
./qrgen -p "Hello, World!"

# カスタムファイル名で出力
./qrgen -p -o myqr.png "Test QR Code"

# 高エラー訂正レベルでPNG出力
./qrgen -p -h -o secure_qr.png "https://example.com"
```

### オプション付き（ASCIIアート）

```bash
# 高エラー訂正レベルで生成
./qrgen -h "https://example.com"

# 中エラー訂正レベルで生成
./qrgen -m "重要なデータ"

# ■記号を使用してQRコードを表示
./qrgen --char "■" "Hello!"

# @記号を使用してQRコードを表示
./qrgen --char "@" "Test"
```
### オプション一覧

- `-l`, `--low` - 低エラー訂正レベル（デフォルト）
- `-m`, `--medium` - 中エラー訂正レベル
- `-q`, `--quartile` - 高エラー訂正レベル（25%訂正）
- `-h`, `--high` - 最高エラー訂正レベル（30%訂正）
- `-p`, `--png` - PNG画像として出力（デフォルト: ASCIIアート）
- `-o`, `--output <ファイル名>` - PNG出力時のファイル名を指定（デフォルト: qrcode.png）
- `--char <文字>` - 黒モジュールに使用する文字を指定（デフォルト: `[]`）
  - 例: `--char "■"`、`--char "@"`、`--char "#"`
- `--help` - ヘルプメッセージを表示
## 出力例

### PNG画像出力

```bash
./qrgen -p "Hello, World!"
```

```
QR code saved to: qrcode.png
Text: Hello, World!
QR Code version: 1
Error correction level: Low
```

PNG画像の仕様：
- 各モジュール: 10x10ピクセル
- ボーダー: 4モジュール
- カラー: 白背景に黒モジュール
- フォーマット: PNG（RGB、3チャンネル）

### ASCIIアート出力（デフォルト[]記号）

```
Text: Hello, World!
QR Code version: 1
Error correction level: Low

    [][][][][][][]  []    []    [][][][][][][]
    []          []  [][]        []          []
    []  [][][]  []    []  []    []  [][][]  []
    ...（以下QRコードパターン）...
```

### ASCIIアート（■記号使用）

```bash
./qrgen --char "■" "Test"
```

```
Text: Test
QR Code version: 1
Error correction level: Low

    ■■■■■■■  ■      ■  ■■■■■■■
    ■          ■    ■■■■  ■          ■
    ■  ■■■  ■  ■■  ■■  ■  ■■■  ■
    ...（以下QRコードパターン）...
```

## クリーンアップ

ビルドファイルを削除：

```bash
make clean
```

## テスト実行

サンプルテキストで動作確認：

```bash
make test
```

## 依存関係

- QR-Code-generator/cpp/ ディレクトリのライブラリファイル
  - qrcodegen.cpp
  - qrcodegen.hpp
- stb_image_write.h（PNG画像出力用、同梱）
- C++11対応コンパイラ（g++, clangなど）

## ライセンス

このツールはQR-Code-generatorライブラリ（MITライセンス）を使用しています。
