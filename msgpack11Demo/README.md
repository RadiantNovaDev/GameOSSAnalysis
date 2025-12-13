# msgpack11 Demo

msgpack11ライブラリを使用したJSONとMsgPackの相互変換CLIツールです。

## 機能

- **json2msgpack**: JSONファイルをMsgPack形式に変換
- **msgpack2json**: MsgPackファイルをJSON形式に変換
- **read**: MsgPackファイルを読み込んでJSON形式で表示
- **validate**: MsgPackファイルの妥当性を検証

## ビルド方法

```bash
make
```

## 使い方

### JSONをMsgPackに変換
```bash
./msgpack_tool json2msgpack sample.json sample.msgpack
```

### MsgPackをJSONに変換
```bash
./msgpack_tool msgpack2json sample.msgpack output.json
```

### MsgPackファイルの内容を表示
```bash
./msgpack_tool read sample.msgpack
```

### MsgPackファイルの検証
```bash
./msgpack_tool validate sample.msgpack
```

## MsgPackの利点

- **コンパクト**: JSONよりもファイルサイズが小さい
- **高速**: パースと生成が高速
- **バイナリ形式**: バイナリデータを効率的に扱える

## 実装について

このツールは以下の機能を提供します：

1. **簡易JSONパーサー**: 基本的なJSON構造（オブジェクト、配列、文字列、数値、真偽値、null）をサポート
2. **MsgPack変換**: msgpack11ライブラリを使用した効率的なシリアライゼーション
3. **JSON出力**: MsgPackデータを人間が読みやすいJSON形式で表示

## 制限事項

- エスケープシーケンスの完全なサポートは未実装
- 深くネストされた構造の処理は簡易的
- より高度なJSON処理には専用のJSONライブラリの使用を推奨
