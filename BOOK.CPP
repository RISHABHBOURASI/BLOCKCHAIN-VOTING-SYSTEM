class Block {
public:
    int index;
    std::string timestamp;
    std::string voterID;   // Encrypted/hashed voter ID
    std::string candidate; // Candidate name
    std::string previousHash;
    std::string hash;
    int nonce;

    Block(int idx, std::string voter, std::string cand, std::string prevHash) {
        index = idx;
        voterID = sha256(voter); // Secure voter ID
        candidate = cand;
        previousHash = prevHash;
        nonce = 0;
        timestamp = std::to_string(time(0));
        hash = calculateHash();
    }

    std::string calculateHash() {
        std::stringstream ss;
        ss << index << timestamp << voterID << candidate << previousHash << nonce;
        return sha256(ss.str());
    }

    void mineBlock(int difficulty) {
        std::string target(difficulty, '0');
        while (hash.substr(0, difficulty) != target) {
            nonce++;
            hash = calculateHash();
        }
        std::cout << "Block mined: " << hash << std::endl;
    }
};
