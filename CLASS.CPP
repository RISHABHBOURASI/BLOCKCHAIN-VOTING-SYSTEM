class Blockchain {
public:
    std::vector<Block> chain;
    int difficulty;
    std::unordered_set<std::string> voters; // Prevent double voting

    Blockchain() {
        chain.push_back(createGenesisBlock());
        difficulty = 3; // Mining difficulty
    }

    Block createGenesisBlock() {
        return Block(0, "0", "Genesis Vote", "0");
    }

    Block getLatestBlock() {
        return chain.back();
    }

    bool addVote(std::string voterID, std::string candidate) {
        // Check if voter already voted
        if (voters.find(voterID) != voters.end()) {
            std::cout << "❌ Voter " << voterID << " has already voted!" << std::endl;
            return false;
        }

        Block newBlock(chain.size(), voterID, candidate, getLatestBlock().hash);
        newBlock.mineBlock(difficulty);
        chain.push_back(newBlock);

        voters.insert(voterID);
        return true;
    }

    bool isChainValid() {
        for (size_t i = 1; i < chain.size(); i++) {
            Block currentBlock = chain[i];
            Block previousBlock = chain[i - 1];

            if (currentBlock.hash != currentBlock.calculateHash()) return false;
            if (currentBlock.previousHash != previousBlock.hash) return false;
        }
        return true;
    }

    void displayResults() {
        std::unordered_map<std::string, int> tally;
        for (size_t i = 1; i < chain.size(); i++) {
            tally[chain[i].candidate]++;
        }

        std::cout << "\n📊 Voting Results:\n";
        for (auto &res : tally) {
            std::cout << res.first << ": " << res.second << " votes\n";
        }
    }
};
