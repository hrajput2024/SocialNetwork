#include <string>
#ifndef POST_H
#define POST_H

class Post {
    public:
        // PRE: none
        // POST: constructs default Post
        Post();
        // PRE: valid args
        // POST: constructs Post with given data
        Post(int profileId, int authorId, std::string message, int likes);

        // PRE: object exists
        // POST: returns message id
        int getMessageId();
        // PRE: object exists
        // POST: sets message id
        void setMessageId(int id);
        // PRE: object exists
        // POST: returns profile id
        int getProfileId();
        // PRE: object exists
        // POST: returns author id
        int getAuthorId();
        // PRE: object exists
        // POST: returns message string
        std::string getMessage();
        // PRE: object exists
        // POST: returns likes count
        int getLikes();
        // PRE: object exists
        // POST: returns URL string (empty for Post)
        virtual std::string getURL();
        // PRE: object exists
        // POST: returns formatted string for display
        virtual std::string toString();

    private:
        int messageId_;
        int profileId_;
        int authorId_;
        std::string message_;
        int likes_;
};

class LinkPost : public Post {
    public:
        // PRE: none
        // POST: constructs default LinkPost
        LinkPost();
        // PRE: valid args
        // POST: constructs LinkPost with given data
        LinkPost(int profileId, int authorId, std::string message, int likes, std::string url);

        // PRE: object exists
        // POST: returns URL string
        std::string getURL();
        // PRE: object exists
        // POST: returns formatted string for display
        std::string toString();

    private:
        std::string url_;
};

#endif
