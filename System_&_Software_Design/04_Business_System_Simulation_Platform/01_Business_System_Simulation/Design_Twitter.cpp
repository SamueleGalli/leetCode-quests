/*
Design a simplified version of Twitter where users can post tweets, follow/unfollow another user, and is able to see the 10 most recent tweets in the user's news feed.

Implement the Twitter class:

* Twitter() Initializes your twitter object.
* void postTweet(int userId, int tweetId) Composes a new tweet with ID tweetId by the user userId. Each call to this function will be made with a unique tweetId.
* List<Integer> getNewsFeed(int userId) Retrieves the 10 most recent tweet IDs in the user's news feed. Each item in the news feed must be posted by users who the user followed or by the user themself. Tweets must be ordered from most recent to least recent.
* void follow(int followerId, int followeeId) The user with ID followerId started following the user with ID followeeId.
* void unfollow(int followerId, int followeeId) The user with ID followerId started unfollowing the user with ID followeeId.


Example 1:

Input
    ["Twitter", "postTweet", "getNewsFeed", "follow", "postTweet", "getNewsFeed", "unfollow", "getNewsFeed"]
    [[], [1, 5], [1], [1, 2], [2, 6], [1], [1, 2], [1]]
    Output
    [null, null, [5], null, null, [6, 5], null, [5]]

    Explanation
        Twitter twitter = new Twitter();
        twitter.postTweet(1, 5); // User 1 posts a new tweet (id = 5).
        twitter.getNewsFeed(1);  // User 1's news feed should return a list with 1 tweet id -> [5]. return [5]
        twitter.follow(1, 2);    // User 1 follows user 2.
        twitter.postTweet(2, 6); // User 2 posts a new tweet (id = 6).
        twitter.getNewsFeed(1);  // User 1's news feed should return a list with 2 tweet ids -> [6, 5]. Tweet id 6 should precede tweet id 5 because it is posted after tweet id 5.
        twitter.unfollow(1, 2);  // User 1 unfollows user 2.
        twitter.getNewsFeed(1);  // User 1's news feed should return a list with 1 tweet id -> [5], since user 1 is no longer following user 2.


Constraints:

* 1 <= userId, followerId, followeeId <= 500
* 0 <= tweetId <= 10^4
* All the tweets have unique IDs.
* At most 3 * 10^4 calls will be made to postTweet, getNewsFeed, follow, and unfollow.
* A user cannot follow himself.
*/

using namespace std;

#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>

struct Data
{
    vector<pair<int, int>> tweet;
    unordered_set<int> follows;
    friend class Twitter;
};

class Twitter
{
    unordered_map<int, Data> twitter_data;
    int time = 0;

public:
    Twitter()
    {
    }

    void postTweet(int userId, int tweetId)
    {
        twitter_data[userId].tweet.push_back({tweetId, time});
        time++;
    }

    vector<int> getNewsFeed(int userId)
    {
        priority_queue<tuple<int, size_t, int>> time_list;
        vector<int> all_tweet;

        for (pair<const int, Data> &element : twitter_data)
        {
            int name_user = element.first;
            vector<pair<int, int>> &tweets = element.second.tweet;
            unordered_set<int>::iterator follower = twitter_data[userId].follows.find(element.first);

            if (!tweets.empty() && (follower != twitter_data[userId].follows.end() || userId == name_user))
                time_list.push({tweets.back().second, tweets.size() - 1, name_user});
        }

        while (!time_list.empty() && all_tweet.size() < 10)
        {
            size_t index = get<1>(time_list.top());
            int user_feed = get<2>(time_list.top());
            vector<pair<int, int>> &actual_element = twitter_data[user_feed].tweet;

            all_tweet.push_back(actual_element[index].first);
            time_list.pop();

            if (index > 0)
                time_list.push({actual_element[index - 1].second, index - 1, user_feed});
        }

        return (all_tweet);
    }

    void follow(int followerId, int followeeId)
    {
        twitter_data[followerId].follows.insert(followeeId);
    }

    void unfollow(int followerId, int followeeId)
    {
        twitter_data[followerId].follows.erase(followeeId);
    }

    ~Twitter()
    {
        twitter_data.clear();
    }
};

/*
    Your Twitter object will be instantiated and called as such:
    Twitter* obj = new Twitter();
    obj->postTweet(userId,tweetId);
    vector<int> param_2 = obj->getNewsFeed(userId);
    obj->follow(followerId,followeeId);
    obj->unfollow(followerId,followeeId);
*/

void print_feed(vector<int> &feed)
{
    cout << "feed = [";
    for (size_t i = 0; i < feed.size(); i++)
    {
        cout << feed[i];
        if (i + 1 < feed.size())
            cout << ", ";
    }
    cout << "];\n\n";
}

int main()
{
    vector<int> feed;
    Twitter *obj = new Twitter();

    obj->postTweet(1, 5); // User 1 posts a new tweet (id = 5).

    feed = obj->getNewsFeed(1);
    print_feed(feed); // User 1's news feed should return a list with 1 tweet id -> [5]. return [5]

    obj->follow(1, 2); // User 1 follows user 2.

    obj->postTweet(2, 6); // User 2 posts a new tweet (id = 6).

    feed = obj->getNewsFeed(1);
    print_feed(feed); // User 1's news feed should return a list with 2 tweet ids -> [6, 5]. Tweet id 6 should precede tweet id 5 because it is posted after tweet id 5.

    obj->unfollow(1, 2); // User 1 unfollows user 2.

    feed = obj->getNewsFeed(1);
    print_feed(feed); // User 1's news feed should return a list with 1 tweet id -> [5], since user 1 is no longer following user 2.

    delete (obj);
}