int main() {
    Blockchain votingSystem;

    std::cout << "🔐 Blockchain Voting System\n";

    votingSystem.addVote("Alice123", "Candidate A");
    votingSystem.addVote("Bob456", "Candidate B");
    votingSystem.addVote("Charlie789", "Candidate A");

    // Duplicate vote attempt
    votingSystem.addVote("Alice123", "Candidate B");

    std::cout << "\n✅ Blockchain valid? "
              << (votingSystem.isChainValid() ? "Yes" : "No") << std::endl;

    votingSystem.displayResults();

    return 0;
}
