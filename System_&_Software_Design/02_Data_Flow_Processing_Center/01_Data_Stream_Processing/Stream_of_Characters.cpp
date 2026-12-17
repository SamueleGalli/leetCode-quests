/*
Design an algorithm that accepts a stream of characters and checks if a suffix of these characters is a string of a given array of strings words.

For example, if words = ["abc", "xyz"] and the stream added the four characters (one by one) 'a', 'x', 'y', and 'z', your algorithm should detect that the suffix "xyz" of the characters "axyz" matches "xyz" from words.

Implement the StreamChecker class:

* StreamChecker(String[] words) Initializes the object with the strings array words.
* boolean query(char letter) Accepts a new character from the stream and returns true if any non-empty suffix from the stream forms a word that is in words.


Example 1:

Input
    ["StreamChecker", "query", "query", "query", "query", "query", "query", "query", "query", "query", "query", "query", "query"]
    [[["cd", "f", "kl"]], ["a"], ["b"], ["c"], ["d"], ["e"], ["f"], ["g"], ["h"], ["i"], ["j"], ["k"], ["l"]]
    Output
    [null, false, false, false, true, false, true, false, false, false, false, false, true]

    Explanation
        StreamChecker streamChecker = new StreamChecker(["cd", "f", "kl"]);
        streamChecker.query("a"); // return False
        streamChecker.query("b"); // return False
        streamChecker.query("c"); // return False
        streamChecker.query("d"); // return True, because 'cd' is in the wordlist
        streamChecker.query("e"); // return False
        streamChecker.query("f"); // return True, because 'f' is in the wordlist
        streamChecker.query("g"); // return False
        streamChecker.query("h"); // return False
        streamChecker.query("i"); // return False
        streamChecker.query("j"); // return False
        streamChecker.query("k"); // return False
        streamChecker.query("l"); // return True, because 'kl' is in the wordlist

Constraints:

* 1 <= words.length <= 2000
* 1 <= words[i].length <= 200
* words[i] consists of lowercase English letters.
* letter is a lowercase English letter.
* At most 4 * 104 calls will be made to query.
*/

using namespace std;

#include <iostream>
#include <vector>
#include <algorithm>

struct Trie
{
    char c;
    Trie *next[26];
    bool finished;

    Trie() : c('\0'), next{}, finished(false)
    {
    }

    Trie(char new_c) : c(new_c), next{}, finished(false)
    {
    }
    friend class StreamChecker;
};

class StreamChecker
{
private:
    Trie *main_stream;
    string total_stream;

    void construct_trie(string &word)
    {
        Trie *this_stream = main_stream;
        for (char character : word)
        {
            int new_char = character - 'a';
            if (!this_stream->next[new_char])
                this_stream->next[new_char] = new Trie(character);
            this_stream = this_stream->next[new_char];
        }
        this_stream->finished = true;
    }

    void delete_trie(Trie *this_trie)
    {
        if (!this_trie)
            return;
        for (int i = 0; i < 26; i++)
        {
            if (this_trie->next[i])
                delete_trie(this_trie->next[i]);
        }
        delete (this_trie);
    }

public:
    StreamChecker(vector<string> &words)
    {
        main_stream = new Trie();

        for (string &word : words)
        {
            reverse(word.begin(), word.end());
            construct_trie(word);
        }
    }

    bool query(char letter)
    {
        int new_char = letter - 'a';
        Trie *this_stream = main_stream;

        total_stream.push_back(letter);

        for (int i = static_cast<int>(total_stream.size()) - 1; i >= 0; i--)
        {
            new_char = total_stream[i] - 'a';

            if (this_stream->next[new_char])
            {
                this_stream = this_stream->next[new_char];
                if (this_stream->finished)
                    return (true);
            }
            else
                return (false);
        }
        return (false);
    }

    ~StreamChecker()
    {
        total_stream.clear();
        delete_trie(main_stream);
    }
};

/*
    Your StreamChecker object will be instantiated and called as such:
    StreamChecker* obj = new StreamChecker(words);
    bool param_1 = obj->query(letter);
*/

int main()
{
    vector<string> words = {"cd", "f", "kl"};
    StreamChecker *obj = new StreamChecker(words);

    bool param_1 = obj->query('a'); // return False
    cout << boolalpha << "param_1 = " << param_1 << endl;

    bool param_2 = obj->query('b'); // return False
    cout << boolalpha << "param_2 = " << param_2 << endl;

    bool param_3 = obj->query('c'); // return False
    cout << boolalpha << "param_3 = " << param_3 << endl;

    bool param_4 = obj->query('d'); // return True, because 'cd' is in the wordlist
    cout << boolalpha << "param_4 = " << param_4 << endl;

    bool param_5 = obj->query('e'); // return False
    cout << boolalpha << "param_5 = " << param_5 << endl;

    bool param_6 = obj->query('f'); // return True, because 'f' is in the wordlist
    cout << boolalpha << "param_6 = " << param_6 << endl;

    bool param_7 = obj->query('g'); // return False
    cout << boolalpha << "param_7 = " << param_7 << endl;

    bool param_8 = obj->query('h'); // return False
    cout << boolalpha << "param_8 = " << param_8 << endl;

    bool param_9 = obj->query('j'); // return False
    cout << boolalpha << "param_9 = " << param_9 << endl;

    bool param_10 = obj->query('k'); // return False
    cout << boolalpha << "param_10 = " << param_10 << endl;

    bool param_11 = obj->query('l'); // return True, because 'kl' is in the wordlist
    cout << boolalpha << "param_11 = " << param_11 << endl;

    delete (obj);
}