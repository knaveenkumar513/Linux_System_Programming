CXX      = g++
CXXFLAGS = -g -std=c++17 -Wall -Wextra -pthread -I../inc

SRC_DIR = ../src
INC_DIR = ../inc
BIN_DIR = ../bin
OBJ_DIR = ../obj

# Object files — server
OBJ_SERVER = $(OBJ_DIR)/main_server.o \
             $(OBJ_DIR)/CentralController.o \
             $(OBJ_DIR)/Authenticator.o \
             $(OBJ_DIR)/RegistryManager.o \
             $(OBJ_DIR)/GlobalPolicyState.o \
             $(OBJ_DIR)/SelectivePolicyState.o \
             $(OBJ_DIR)/Logger.o

# Object files — client (now includes ClientNode)
OBJ_CLIENT = $(OBJ_DIR)/client.o \
             $(OBJ_DIR)/ClientNode.o

# Default: build both
all: $(BIN_DIR)/server $(BIN_DIR)/client
	@mkdir -p ../data

# ── Server binary ─────────────────────────────────────────────────────────────
$(BIN_DIR)/server: $(OBJ_SERVER)
	$(CXX) $(CXXFLAGS) -o $@ $^

# ── Client binary ─────────────────────────────────────────────────────────────
$(BIN_DIR)/client: $(OBJ_CLIENT)
	$(CXX) $(CXXFLAGS) -o $@ $^

# ── Object rules ─────────────────────────────────────────────────────────────
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# ── Clean ─────────────────────────────────────────────────────────────────────
clean:
	rm -f $(OBJ_DIR)/*.o $(BIN_DIR)/server $(BIN_DIR)/client ../data/cpee.log

# ── Clean data (registry) — use only to wipe all registered nodes ─────────────
cleandata:
	rm -f ../data/registry.dat ../data/policies.dat
