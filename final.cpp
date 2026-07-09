#include<iostream>
#include<fstream>
#include<cstring>
#include <cstdlib>
using namespace std;

class helper;
class Date;
class object;
class Pages;
class User;
class Controller;
class Post;
class comment;
class memories;

class helper
{
public:	
	static void intToStr(int num, char* buffer)
	{
		int i = 0;
		bool isNegative = false;

		if (num == 0) {
			buffer[i++] = '0';
			buffer[i] = '\0';
			return;
		}

		if (num < 0) {
			isNegative = true;
			num = -num;
		}

		while (num != 0) {
			buffer[i++] = (num % 10) + '0';
			num = num / 10;
		}

		if (isNegative) {
			buffer[i++] = '-';
		}

		buffer[i] = '\0';

		// Reverse the string
		for (int j = 0; j < i / 2; j++) {
			char temp = buffer[j];
			buffer[j] = buffer[i - 1 - j];
			buffer[i - 1 - j] = temp;
		}
	}
	static int strlength(const char* buffer)
	{
		int len = 0;
		for (int i = 0; buffer[i] != '\0'; i++)
		{
			len++;
		}
		return len;
	}
	static int stringToInt(const char* str) {
		int num = 0;
		for (int i = 0; str[i] != '\0'; i++) {
			num = num * 10 + (str[i] - '0');
		}
		return num;
	}
	static char* getStringFromBuffer(char* buffer)
	{
		int len = strlength(buffer);
		char* string = 0;
		if (len > 0)
		{
			string = new char[len + 1];
			strcopy(string, buffer);
		}
		return string;
	}
	static void strcopy(char*& dest, const char* srs)
	{
		int i = 0;
		for (; srs[i] != '\0'; i++)
		{
			dest[i] = srs[i];
		}
		dest[i] = '\0';
	}
	static bool compare(char* str1, const char* str2)
	{
		int i = 0;
		while (str1[i] != '\0' && str2[i] != '\0')
		{
			if (str1[i] != str2[i])
			{
				return false;
			}
			i++;
		}
		return str1[i] == '\0' && str2[i] == '\0';
	}
};
class Date
{
private:
	int Day;
	int Year;
	int Month;
public:
	Date()
	{
		Day = 00;
		Month = 00;
		Year = 0000;
	}
	int getday()
	{
		return Day;
	}
	int getyear()
	{
		return Year;
	}
	int getmonth()
	{
		return Month;
	}
	void PrintDate()const
	{
		cout << Day << " / " << Month << " / " << Year;
	}
	int CompareDate(Date& obj)const
	{
		if (this->Year == obj.Year && this->Month == obj.Month && this->Day == obj.Day)
		{
			return 1;
		}
		else return 0;
	}
	int CompareDayAndmonth(Date*& obj)
	{
		if (this->Month == obj->Month && this->Day == obj->Day)
		{
			return 1;
		}
		else return 0;

	}
	void SetDate(int day, int month, int year)
	{
		Day = day;
		Month = month;
		Year = year;

	}

};
class object
{
private:
	char* Id;
	int totalpost;
	Post** TimeLine;
public:
	object();
	~object();
	char* GetId();
	void ViewTimeLine();
	void SetId(char* id);
	virtual void PrintName();
	void AddPostToTimeLine(Post* post);
	void ViewTimeLineWithDate(Date date, int j);

};
class Pages :public object
{
private:
	char* Title;
public:
	Pages();
	~Pages();
	void print();
	void ViewPage();
	void PrintName();
	void LoadDataFromFile(fstream& file);
};
class User :public object
{
private:
	char* fName;
	char* lName;
	User** Friends;
	int friendcount;
	int likepagecount;
	Pages** LikedPages;
public:
	User();
	~User();
	char* getfname();
	char* getlname();
	void PrintName();
	int getfriendcount();
	void viewfriendlist();
	void viewlikedpages();
	User* getfriend(int i);
	int getlikedpagecount();
	void LikePage(Pages* page);
	Pages* getlikedpages(int i);
	void AddFriend(User* someone);
	void LoadDataFromFile(fstream& file);
};
class Controller
{
	int totalUsers;
	int totalpages;
	int totalposts;
	User** AllUser;
	Post** AllPosts;
	Pages** AllPages;
	Date* CurrentDate;
	User* currentuser;
	Post* currentpost;
	Pages* currentpage;
public:
	void run();
	void home();
	Controller();
	~Controller();
	int LoadData();

	User* GetUserByID(const char* id);
	Post* GetPostById(const char* id);
	Pages* GetPageById(const char* id);

	object* searchobjectbyid(char* id);
	User* SearchUserByID(const char* id);
	Post* SearchPostById(const char* id);
	Pages* SearchPageByID(const char* id);

	void LoadUsersFromFile(fstream& file);
	void LoadPagesFromFile(fstream& file);
	void LinkUsersAndPages(fstream& file);
	void LoadPostsFromFile(fstream& file);
	void LoadCommentsFromFile(fstream& file);

	void setcurrentuser(const char* user);
	void setcurrentpost(const char* post);
	void setcurrentpage(const char* post);
	void SetSystemDate(int day, int month, int year);

	Date* getcurrentdate();
	void SeeYourMemories();
	void ShareMemory(char* id, char* descript);
	void PostComment(const char* postid, const char* text);
};
class Post
{
protected:
	char* Id;
	char* Text;
	int totalLikes;
	object** LikedBy;
	object* SharedBy;
	Date* SharedDate;
	comment** comments;
	int totalcomments = 0;
	Date* currentdate;
public:
	Post();
	~Post();

	char* getId();
	object* GetSharedBy();
	Date* GetSharedDate();

	void SetId(char* id);
	void SetSharedBy(char* sharedby, Controller& controller);

	virtual void ViewPost();
	void ViewLikedList();

	int comparedates(Date date);
	int comparebasedondayandmonth(Date* date);

	void LikePost(object* liker);
	virtual void printcomment() {}
	void LoadDataFromFile(fstream& file, Controller& ctr1);
	void addcomment(char* commentid, object* postedby, char* text);

	void setcurrentdate(Date* date)
	{
		currentdate = date;
	}
	Date* getcurrentdate()
	{
		return currentdate;
	}
};
class comment :public Post
{
private:
	char* Text;
	static int n;
	char* CommentID;
	object* Postedby;
public:
	comment();
	~comment();
	void getpostedby();
	void printcomment();
	char* getcommentid();
	char* getcommentText();
	void setcommentid(char* id);
	void setcommentText(char* text);
	void setcomment(char*, object*&, char*);
};
int comment::n = 0;
class memory : public Post
{
private:
	Post* oldPost;
	int totalYears;

public:

	memory() : Post() 
	{
		oldPost = nullptr;
		totalYears = 0;
	}
	memory(Post* original, const char* text, Date currentdate, object* sharedby) : Post()
	{
		oldPost = original;

		if (text)
		{
			int length = helper::strlength(text);
			char* string = 0;
			if (length > 0)
			{
				Text = new char[length + 1];
				helper::strcopy(Text, text);
			}
		}
		else
		{
			Text = new char[2];
			helper::strcopy(Text, "");
		}

		if (oldPost)
			totalYears = currentdate.getyear() - oldPost->GetSharedDate()->getyear();
		else
			totalYears = 0;

		SharedBy = sharedby;
	}
	void ViewPost()
	{
		if (GetSharedBy())
		{
			cout << "~~~ ";
			GetSharedBy()->PrintName();
			cout << " shared a memory ~~~(1h) " << endl;
			if (Text && Text[0] != '\0')
			{
				cout << "\t\t\"" << Text << "\"" << endl;
			}
			cout << "\t\t~~~ " << totalYears << " years ago~~~ " << endl;

		}
		else 
		{
			cout << " someone shared a memory ";
		}

		if (oldPost)
		{
			cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;

			oldPost->ViewPost();
			cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
		}
	}
	void newMemory(char* id, char* text, Post* post, object* sharedby, Date* date)
	{
		Id = id;
		Text = text;
		oldPost = post;
		SharedBy = sharedby;
		SharedDate = date;
		totalYears = date->getyear() - oldPost->GetSharedDate()->getyear();
	}
	~memory() 
	{

	}
};


/////////////////////////////////////////////////CONTROLER CLASS FUNCTIONS STARTS HERE ////////////////////////////////////////////////////////////////////


void Controller::run()
{
	cout << endl << "-----------------------------      ***WELCOME TO YOUR OWN PERSONAL SOCIAL APP GIRL***      -----------------------------" << endl << endl << endl;
	//load all data from files
	LoadData();

	SetSystemDate(17, 4, 2024);
	setcurrentuser("u7");
	setcurrentpost("post5");
	setcurrentpage("p1");

	// Set system date
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";
	cout << "Command:                Set current System Date 17 4 2024" << endl;
	cout << "System Date:            ";
	CurrentDate->PrintDate(); cout << endl;
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// Set current user 
	cout << "Command:                Set current user \"" << currentuser->GetId() << "\"\n";
	cout << currentuser->getfname();
	cout << " " << currentuser->getlname() << " successfully set as Current User\n";
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// Set current post 
	cout << "Command:                Set current post \"" << currentpost->getId() << "\"\n";
	cout << currentpost->getId() << " successfully set as Current Post\n";
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// Set current Page
	cout << "Command:                Set current Page \"" << currentpage->GetId(); cout << "\"\n";
	currentpage->PrintName(); cout << " successfully set as Current Page\n";
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View Friend List
	cout << "Command:                  View Friend List\n";
	currentuser->viewfriendlist();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View Liked Pages
	cout << "Command:                  View Liked pages\n";
	currentuser->viewlikedpages();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View Timeline
	cout << "Command:                  View TimeLine\n";
	currentuser->ViewTimeLine();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View Liked List a post
	cout << "Command:                  ViewLikedList("; cout << currentpost->getId(); cout << ")\n";
	currentpost->ViewLikedList();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// Like a post
	cout << "Command:                   LikePost("; cout << currentpost->getId(); cout << ")\n";
	currentpost->LikePost(currentuser);
	currentuser->PrintName(); cout << " liked "; cout << currentpost->getId(); cout << endl;
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View Liked List of post
	cout << "Command:                  ViewLikedList("; cout << currentpost->getId(); cout << ")\n";
	currentpost->ViewLikedList();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View Page 
	cout << "Command:                  ViewPage(" << currentpage->GetId() << ")\n";
	currentpage->ViewPage();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View post
	cout << "Command:                  ViewPost("; cout << currentpost->getId(); cout << ")\n";
	currentpost->ViewPost();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";



	// Add Comment
	cout << "Command:                  Post comment("; cout << currentpost->getId(); cout << " \"Thanks for the wishes\" )\n";
	PostComment("post8", "Thanks for the wishes");
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View post
	cout << "Command:                  ViewPost("; cout << currentpost->getId(); cout << ")\n";
	currentpost->ViewPost();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View home page 
	cout << "Command:                  View Home Page \"" << currentuser->GetId() << "\"\n";
	home();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";

	// View memories of current date 
	cout << "Command:                  View Memories\"" << currentuser->GetId() << "\"\n";
	SeeYourMemories();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// Share memory
	char shared[10] = "post10";
	char description[70] = "Never thought I will be specialist in this field…";
	cout << "Command:                  Share Memory (\"" << shared << "\" , " << "\"" << description << "\")\n";
	ShareMemory(shared, description);
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


	// View Timeline
	cout << "Command:                  View TimeLine\n";
	currentuser->ViewTimeLine();
	cout << "\n---------------------------------------------------------------------------------------------------------------\n\n";


}
void Controller::home()
{
	currentuser->PrintName(); cout << " - Home Page" << endl << endl;


	int day = CurrentDate->getday();
	int month = CurrentDate->getmonth();
	int year = CurrentDate->getyear();
	Date temp;

	for (int j = 0; j < 4; j++)
	{
		temp.SetDate(day, month, year);
		currentuser->ViewTimeLineWithDate(temp, j);

		for (int i = 0; i < currentuser->getfriendcount(); i++)
		{
			(currentuser->getfriend(i))->ViewTimeLineWithDate(temp, j);
		}

		for (int i = 0; i < currentuser->getlikedpagecount(); i++)
		{
			(currentuser->getlikedpages(i))->ViewTimeLineWithDate(temp, j);
		}

		day = day - 1;

	}



}
Controller::Controller()
{
	AllUser = nullptr;
	AllPages = nullptr;
	AllPosts = nullptr;
	totalUsers = 0;
	totalpages = 0;
	totalposts = 0;
	currentuser = nullptr;
	currentpost = nullptr;
	currentpage = nullptr;
	CurrentDate = nullptr;
}
Controller::~Controller()
{
	if (AllUser != nullptr)
	{
		for (int i = 0; i < totalUsers; i++)
		{
			delete AllUser[i];
		}
		delete[]AllUser;
	}
	if (AllPages != nullptr)
	{
		for (int i = 0; i < totalpages; i++)
		{
			delete AllPages[i];
		}
		delete[]AllPages;
	}
	if (AllPosts != nullptr)
	{
		for (int i = 0; i < totalposts; i++)
		{
			if (i == 7) cout << "";
			delete AllPosts[i];
		}
		delete[]AllPosts;
	}
}
int Controller::LoadData()
{
	fstream UserFile("Users.txt");
	fstream PageFile("Pages.txt");
	fstream LinkFile("links.txt");
	fstream PostFile("posts.txt");
	fstream CommentFile("Comments.txt");

	if (UserFile.is_open())
	{
		LoadUsersFromFile(UserFile);
	}
	else
	{
		cout << "!ERROR: Unable to Open User File. Cannot Proceed Further. " << endl;
		return 0;
	}

	if (PageFile.is_open())
	{
		LoadPagesFromFile(PageFile);
	}
	else
	{
		cout << "!ERROR: Unable to Open Page File. Cannot Proceed Further. " << endl;
		return 0;
	}

	if (LinkFile.is_open())
	{
		LinkUsersAndPages(LinkFile);
	}
	else
	{
		cout << "!ERROR: Unable to Open Friends and Liked Pages File. Cannot Proceed Further. " << endl;
		return 0;
	}

	if (PostFile.is_open())
	{
		LoadPostsFromFile(PostFile);
	}
	else
	{
		cout << "!ERROR: Unable to Open Post File. Cannot Proceed Further. " << endl;
		return 0;
	}

	if (CommentFile.is_open())
	{
		LoadCommentsFromFile(CommentFile);
	}
	else
	{
		cout << "!ERROR: Unable to Open Comment File. Cannot Proceed Further. " << endl;
		return 0;
	}

	UserFile.close();
	PageFile.close();
	LinkFile.close();
	PostFile.close();
	CommentFile.close();

	return 1;
}
Date* Controller::getcurrentdate()
{
	return CurrentDate;
}
void Controller::SeeYourMemories()
{
	int memorycheck = 0;
	for (int i = 0; i < totalposts; i++)
	{
		if (AllPosts[i]->comparebasedondayandmonth(CurrentDate))
		{
			int diff = getcurrentdate()->getyear() - (AllPosts[i]->GetSharedDate())->getyear();
			if (diff > 0)
			{
				cout << "On This Day " << diff << " Years ago:" << endl;
				cout << "\t";
				AllPosts[i]->ViewPost();
				memorycheck++;
			}
		}
	}
	if (memorycheck == 0)
		cout << "no memory" << endl;
}
User* Controller::GetUserByID(const char* id)
{
	return SearchUserByID(id);
}
Post* Controller::GetPostById(const char* id)
{
	return SearchPostById(id);
}
Pages* Controller::GetPageById(const char* id)
{
	return SearchPageByID(id);
}
object* Controller::searchobjectbyid(char* id)
{
	if (SearchUserByID(id))
		return SearchUserByID(id);
	else if (SearchPageByID(id))
		return SearchPageByID(id);
	else return nullptr;

}
User* Controller::SearchUserByID(const char* id)
{
	for (int i = 0; i < totalUsers; i++)
	{
		if (helper::compare(AllUser[i]->GetId(), id) == 1)
			return AllUser[i];
	}
	return nullptr;
}
Post* Controller::SearchPostById(const char* id)
{
	for (int i = 0; i < totalposts; i++)
	{
		if (helper::compare(AllPosts[i]->getId(), id) == 1)
			return AllPosts[i];
	}
	return nullptr;
}
void Controller::setcurrentuser(const char* user)
{
	currentuser = GetUserByID(user);
}
void Controller::setcurrentpost(const char* post)
{
	currentpost = GetPostById(post);
}
void Controller::setcurrentpage(const char* page)
{
	currentpage = GetPageById(page);
}
void Controller::LoadUsersFromFile(fstream& file)
{
	file >> totalUsers;
	AllUser = new User * [totalUsers];

	for (int i = 0; i < totalUsers; i++)
	{
		AllUser[i] = new User();
		AllUser[i]->LoadDataFromFile(file);
	}

}
void Controller::LoadPagesFromFile(fstream& file)
{
	file >> totalpages;
	AllPages = new Pages * [totalpages];

	for (int i = 0; i < totalpages; i++)
	{
		AllPages[i] = new Pages();
		AllPages[i]->LoadDataFromFile(file);
	}

}
void Controller::LoadPostsFromFile(fstream& file)
{

	file >> totalposts;
	AllPosts = new Post * [totalposts];

	for (int i = 0; i < totalposts; i++)
	{
		AllPosts[i] = new Post();
		AllPosts[i]->LoadDataFromFile(file, *this);
		object* sharedby = AllPosts[i]->GetSharedBy();

		if (sharedby != nullptr)
		{
			sharedby->AddPostToTimeLine(AllPosts[i]);
		}


	}

}
void Controller::LinkUsersAndPages(fstream& file)
{
	char userID[100];
	file >> userID;

	while (helper::compare(userID, "-1") != 1)
	{
		User* temp = SearchUserByID(userID);
		if (temp != nullptr)
		{
			char friendID[100];
			file >> friendID;

			while (helper::compare(friendID, "-1") != 1)
			{
				User* friendUser = SearchUserByID(friendID);
				if (friendUser != nullptr)
				{
					temp->AddFriend(friendUser);
				}

				file >> friendID;
			}

			char pageID[100];
			file >> pageID;

			while (helper::compare(pageID, "-1") != 1)
			{
				Pages* likedPage = SearchPageByID(pageID);

				if (likedPage != nullptr)
				{
					temp->LikePage(likedPage);
				}

				file >> pageID;
			}

		}
		file >> userID;
	}
}
Pages* Controller::SearchPageByID(const char* id)
{
	for (int i = 0; i < totalpages; i++)
	{
		if (helper::compare(AllPages[i]->GetId(), id) == 1)
			return AllPages[i];
	}
	return nullptr;
}
void Controller::LoadCommentsFromFile(fstream& file)
{
	int total;
	file >> total;
	if (total > 0)
	{
		for (int i = 0; i < total; i++)
		{
			char commentid[10], postid[10], postedby[10], text[100];
			file >> commentid >> postid >> postedby;
			file.ignore();
			file.getline(text, 100);
			SearchPostById(postid)->addcomment(commentid, searchobjectbyid(postedby), text);
		}
	}

}
void Controller::ShareMemory(char* id, char* text)
{
	if (id == nullptr && text == nullptr)
	{
		cout << "                                           NO MEMORIESSSS                                                  \n\n";
		cout << "--------------------------------------------------------------------------------------------\n";
	}
	else
	{
		Post* originalPost = GetPostById(id);
		if (!originalPost)
		{
			cout << "NO Post Found with ID \"" << id << "\"" << endl;
			return;
		}


		memory* oldPost = new memory;

		Post** newPosts = new Post * [totalposts + 1];
		for (int i = 0; i < totalposts; i++)
		{
			newPosts[i] = AllPosts[i];
		}
		newPosts[totalposts++] = oldPost;
		delete[] AllPosts;
		AllPosts = newPosts;

		char token[5] = "post";
		char buffer[20];
		helper::intToStr(totalposts+1, buffer);
		int len1 = helper::strlength(token);
		int len2 = helper::strlength(buffer);
		char* postID = new char[len1 + len2 + 1];
		for (int i = 0; i < (len1 + len2); i++)
		{
			for (int j = 0; j < len1; j++)
			{
				postID[i++] = token[j];
			}
			for (int j = 0; j < len2; j++)
			{
				postID[i++] = buffer[j];
			}
		}
		postID[len1 + len2] = '\0';

		int textlength = helper::strlength(text);

		char* memoryText = new char[textlength + 1];
		for (int i = 0; i < textlength; i++)
		{
			memoryText[i] = text[i];
		}
		memoryText[textlength] = '\0';

		// Create memory post
		oldPost->newMemory(postID, memoryText, originalPost, currentuser, CurrentDate);

		// Add to timeline
		currentuser->AddPostToTimeLine(oldPost);
	}
}
void Controller::SetSystemDate(int day, int month, int year)
{
	CurrentDate = new Date();
	CurrentDate->SetDate(day, month, year);
	for (int i = 0; i < totalposts; i++)
	{
		AllPosts[i]->setcurrentdate(CurrentDate);
	}

}
void Controller::PostComment(const char* postid, const char* text)
{
	char* description = new char[200];
	helper::strcopy(description, text);

	GetPostById(postid)->addcomment(nullptr, currentuser, description);
	delete[]description;

}



/////////////////////////////////////////////////CONTROLER CLASS FUNCTIONS ENDS HERE //////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////USER CLASS FUNCTIONS STARTS HERE /////////////////////////////////////////////////////////////////////////


User::User()
{
	fName = nullptr;
	lName = nullptr;
	Friends = nullptr;
	LikedPages = nullptr;
	friendcount = 0;
	likepagecount = 0;
}
User::~User()
{
	if (fName != nullptr)delete[]fName;
	if (lName != nullptr)delete[]lName;

	if (Friends != nullptr)
	{
		for (int i = 0; i < friendcount; i++)
			Friends[i] = nullptr;

		delete[] Friends;
	}

	if (LikedPages != nullptr)
	{
		for (int i = 0; i < likepagecount; i++)
			LikedPages[i] = nullptr;

		delete[] LikedPages;
	}
}
char* User::getfname()
{
	return fName;
}
char* User::getlname()
{
	return lName;
}
void User::PrintName()
{
	cout << getfname() << " " << getlname();
}
int User::getfriendcount()
{
	return friendcount;
}
void User::viewfriendlist()
{
	cout << endl << fName << " " << lName << " - Friend List:" << endl << endl;
	// prints all friends of a user
	for (int i = 0; i < friendcount; i++)
	{
		cout << Friends[i]->GetId() << " - " << Friends[i]->fName << " " << Friends[i]->lName << endl;
	}
}
void User::viewlikedpages()
{
	cout << endl << fName << " " << lName << " - Liked Pages:" << endl << endl;
	for (int i = 0; i < likepagecount; i++)
	{
		LikedPages[i]->print();
	}
}
User* User::getfriend(int i)
{
	return Friends[i];
}
int User::getlikedpagecount()
{
	return likepagecount;
}
void User::LikePage(Pages* page)
{
	if (LikedPages == nullptr)
	{
		LikedPages = new Pages * [10];
	}
	if (likepagecount < 10)
	{
		LikedPages[likepagecount++] = page;
	}
}
Pages* User::getlikedpages(int i)
{
	return LikedPages[i];
}
void User::AddFriend(User* someone)
{
	if (Friends == nullptr)
	{
		Friends = new User * [10];
	}
	if (friendcount < 10)
	{
		Friends[friendcount++] = someone;
	}
}
void User::LoadDataFromFile(fstream& file)
{
	char UserID[100];
	char UserFirstName[100];
	char UserLastName[100];


	file >> UserID;
	file >> UserFirstName;
	file >> UserLastName;


	SetId(UserID);


	int length = helper::strlength(UserFirstName);
	fName = new char[length + 1];
	for (int i = 0; i < length; i++) {
		fName[i] = UserFirstName[i];
	}
	fName[length] = '\0';


	length = helper::strlength(UserLastName);
	lName = new char[length + 1];
	for (int i = 0; i < length; i++) {
		lName[i] = UserLastName[i];
	}
	lName[length] = '\0';

}


/////////////////////////////////////////////////USER CLASS FUNCTIONS ENDS HERE ///////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////PAGES CLASS FUNCTIONS STARTS HERE ////////////////////////////////////////////////////////////////////////


Pages::Pages()
{
	Title = nullptr;
}
Pages::~Pages()
{
	if (Title != nullptr)
	{
		delete[]Title;
	}

}
void Pages::print()
{
	cout << GetId() << " - " << Title << endl;
}
void Pages::ViewPage()
{
	this->ViewTimeLine();
}
void Pages::PrintName()
{
	cout << Title;
}
void Pages::LoadDataFromFile(fstream& file)
{
	char pageID[100];
	char pageTittle[100];


	file >> pageID;
	file.ignore();
	file.getline(pageTittle, 100);


	SetId(pageID);

	int length = helper::strlength(pageTittle);
	Title = new char[length + 1];
	for (int i = 0; i < length; i++) {
		Title[i] = pageTittle[i];
	}
	Title[length] = '\0';

}


/////////////////////////////////////////////////PAGES CLASS FUNCTIONS ENDS HERE ///////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////OBJECT CLASS FUNCTIONS STATS HERE /////////////////////////////////////////////////////////////////////////


object::object()
{
	Id = nullptr;
	TimeLine = nullptr;
	totalpost = 0;
}
object::~object()
{
	if (Id) delete[]Id;

	for (int i = 0; i < totalpost; i++)
	{
		TimeLine[i] = nullptr;

	}
	delete[] TimeLine;

}
char* object::GetId()
{
	return Id;
}
void object::PrintName()
{
	if (this->Id[0] == 'u')
	{
		this->PrintName();
	}
	if (this->Id[0] == 'p')
	{
		this->PrintName();
	}
}
void object::ViewTimeLine()
{
	if (totalpost > 0)
	{
		PrintName();
		cout << " - TimeLine:" << endl << endl;

		for (int i = 0; i < totalpost; i++)
		{
			TimeLine[i]->ViewPost();
			cout << endl;
		}
	}
	else
	{
		cout << "Timeline is empty!" << endl;
	}

}
void object::SetId(char* id)
{
	int length = helper::strlength(id);
	Id = new char[length + 1];
	helper::strcopy(Id, id);
}
void object::AddPostToTimeLine(Post* post)
{
	if (totalpost == 0)
		TimeLine = new Post * [10];

	TimeLine[totalpost] = new Post;
	TimeLine[totalpost++] = post;
}
void object::ViewTimeLineWithDate(Date date, int j)
{
	if (totalpost > 0)
	{
		for (int i = 0; i < totalpost; i++)
		{
			if (TimeLine[i]->comparedates(date))
			{
				TimeLine[i]->ViewPost();
				cout << endl;
			}
		}
	}

}


/////////////////////////////////////////////////OBJECT CLASS FUNCTIONS ENDS HERE ////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////POST CLASS FUNCTIONS ENDS HERE //////////////////////////////////////////////////////////////////////////


Post::Post()
{
	Id = nullptr;
	Text = nullptr;
	totalLikes = 0;

	LikedBy = nullptr;

	comments = new comment * [10];
	for (int i = 0; i < 10; i++)
	{
		comments[i] = nullptr;
	}

	SharedBy = nullptr;
	SharedDate = nullptr;
	currentdate = nullptr;
}
Post::~Post()
{
	if (Id)delete[]Id;
	if (Text)delete[]Text;

	if (LikedBy != nullptr) {
		delete[] LikedBy;
	}

	if (comments != nullptr)
	{
		for (int i = 0; i < totalcomments; i++)
		{
			delete comments[i];
		}
		delete[] comments;
	}

	if (SharedDate != nullptr) {
		delete SharedDate;
	}

}
char* Post::getId()
{
	return Id;
}
void Post::ViewPost()
{
	int day = getcurrentdate()->getday();
	int monthh = getcurrentdate()->getmonth();
	int year = getcurrentdate()->getyear();


	cout << "--"; SharedBy->PrintName();
	cout << "(";

	if (year == GetSharedDate()->getyear() && monthh == GetSharedDate()->getmonth())
	{

		if (day == GetSharedDate()->getday())
		{
			cout << "1h";
		}
		else if (day - 1 == GetSharedDate()->getday())
		{
			cout << "1d";
		}
		else if (day - 2 == GetSharedDate()->getday())
		{
			cout << "2d";
		}
		else if (day - 3 == GetSharedDate()->getday())
		{
			cout << "3d";
		}
		else
		{
			GetSharedDate()->PrintDate();
		}
	}
	else
	{
		GetSharedDate()->PrintDate();
	}
	
	cout << " )" << endl;

	cout << "             \"" << Text << "\"" << endl;

	// print comments of the post
	for (int i = 0; i < totalcomments; i++)
	{
		comments[i]->printcomment();
	}

}
void Post::ViewLikedList()
{
	cout << "Post Liked By:" << endl << endl;

	for (int i = 0; i < totalLikes; i++)
	{
		cout << LikedBy[i]->GetId() << " - "; LikedBy[i]->PrintName();
		cout << endl;
	}
}
void Post::SetId(char* id)
{
	int length = helper::strlength(id);
	Id = new char[length + 1];
	helper::strcopy(Id, id);
}
object* Post::GetSharedBy()
{
	return SharedBy;
}
Date* Post::GetSharedDate()
{
	return SharedDate;
}
int Post::comparedates(Date date)
{
	return SharedDate->CompareDate(date);
}
void Post::LikePost(object* liker)
{
	if (totalLikes < 10)
	{
		LikedBy[totalLikes++] = liker;
	}
}
int Post::comparebasedondayandmonth(Date* date)
{
	return SharedDate->CompareDayAndmonth(date);
}
void Post::LoadDataFromFile(fstream& file, Controller& ctr1)
{
	char id[100];
	char day[10];
	char month[10];
	char year[10];
	char text[200];
	char sharedby[10];
	char likedby[10][10] = { '\0' };

	file >> id;
	file >> day;
	file >> month;
	file >> year;
	file.ignore();
	file.getline(text, 200);
	file >> sharedby;
	totalLikes = 0;

	for (int i = 0; i < 10; i++)
	{
		char buffer[10];
		file >> buffer;

		if (helper::compare(buffer, "-1") == 1)
		{
			break;
		}
		else
		{
			for (int j = 0; j < 4; j++)
			{
				likedby[i][j] = buffer[j];
			}

			likedby[i][4] = '\0';
			totalLikes++;
		}

	}


	SetId(id);


	SharedDate = new Date();
	SharedDate->SetDate(helper::stringToInt(day), helper::stringToInt(month), helper::stringToInt(year));


	int length = helper::strlength(text);
	Text = new char[length + 1];
	helper::strcopy(Text, text);

	SetSharedBy(sharedby, ctr1);


	if (totalLikes > 0) {
		LikedBy = new object * [10];

		for (int i = 0; i < totalLikes; i++)
		{
			LikedBy[i] = ctr1.searchobjectbyid(likedby[i]);
		}
	}

}
void Post::SetSharedBy(char* sharedby, Controller& controller)
{
	SharedBy = controller.searchobjectbyid(sharedby);
}
void Post::addcomment(char* commentid, object* postedby, char* text)
{
	if (totalcomments < 10)
	{
		comments[totalcomments] = new comment;
		comments[totalcomments]->setcomment(commentid, postedby, text);
		totalcomments++;
	}

}


/////////////////////////////////////////////////POST CLASS FUNCTIONS ENDS HERE /////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////COMMENT CLASS FUNCTIONS STARTS HERE ////////////////////////////////////////////////////////////////////////


comment::comment()
{
	CommentID = nullptr; Text = nullptr; Postedby = nullptr;
}
comment::~comment()
{
	if (CommentID)
		delete CommentID;
	if (Text)
		delete Text;
}
void comment::getpostedby()
{
	return Postedby->PrintName();
}
void comment::printcomment()
{
	cout << "\t\t\t"; Postedby->PrintName(); cout << ":" << getcommentText() << endl;
}
char* comment::getcommentid()
{
	return CommentID;
}
char* comment::getcommentText()
{
	return Text;
}
void comment::setcommentid(char* id)
{
	int length = helper::strlength(id);
	CommentID = new char[length + 1];
	helper::strcopy(CommentID, id);
}
void comment::setcommentText(char* text)
{
	int length = helper::strlength(text);
	Text = new char[length + 1];
	helper::strcopy(Text, text);
}
void comment::setcomment(char* commentid, object*& postedby, char* text)
{
	if (commentid == nullptr)
	{

		char token[5] = "c";
		char buffer[20];

		helper::intToStr(++n, buffer);

		int len1 = helper::strlength(token);
		int len2 = helper::strlength(buffer);

		char* cid = new char[len1 + len2 + 1];

		for (int i = 0; i < (len1 + len2); i++)
		{
			for (int j = 0; j < len1; j++)
			{
				cid[i++] = token[j];
			}
			for (int j = 0; j < len2; j++)
			{
				cid[i++] = buffer[j];
			}
		}
		cid[len1 + len2] = '\0';


		setcommentid(cid);
	}
	else
	{

		setcommentid(commentid);
		n++;
	}

	setcommentText(text);
	Postedby = postedby;

}


/////////////////////////////////////////////////COMMENT CLASS FUNCTIONS ENDS HERE ////////////////////////////////////////////////////////////////////////


int main()
{
	Controller myApp;
	myApp.run();
}