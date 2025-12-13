CXX = g++
CXXFLAGS = -std=c++11 -Wall -I..
TARGET = json_tool
SRC = json_tool.cpp
JSON11_SRC = ../json11/json11.cpp

all: $(TARGET)

$(TARGET): $(SRC) $(JSON11_SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) $(JSON11_SRC)

clean:
	rm -f $(TARGET) $(TARGET).exe

test: $(TARGET)
	@echo "=== テスト1: サンプルJSONファイルの作成 ==="
	@echo '{"name":"Taro","age":30,"city":"Tokyo"}' > test.json
	@echo ""
	@echo "=== テスト2: JSONファイルの読み込み ==="
	./$(TARGET) read test.json
	@echo ""
	@echo "=== テスト3: JSON妥当性検証 ==="
	./$(TARGET) validate test.json
	@echo ""
	@echo "=== テスト4: キーの値を取得 ==="
	./$(TARGET) get test.json name
	@echo ""
	@echo "=== テスト5: JSON整形 ==="
	./$(TARGET) format test.json test_formatted.json
	@cat test_formatted.json
	@echo ""
	@echo "=== テスト完了 ==="
	@rm -f test.json test_formatted.json

.PHONY: all clean test
