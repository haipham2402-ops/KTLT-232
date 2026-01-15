#ifndef _H_STUDY_IN_PINK_2_H_
#define _H_STUDY_IN_PINK_2_H_
#include <string>
#include <algorithm>
#include "main.h"
using namespace std;

// Forward declaration
class MapElement;
class MovingObject;
class Position;
class Configuration;
class Map;
class Sherlock;
class Watson;
class Criminal;
class RobotS;
class RobotW;
class RobotSW;
class RobotC;
class BaseBag;
class ArrayMovingObject;
class StudyPinkProgram;

class Character;
class BaseItem;
class Robot;
// class BaseBag;
// class SherlockBag;
// class WatsonBag;

class TestStudyInPink;

enum ItemType { MAGIC_BOOK, ENERGY_DRINK, FIRST_AID, EXCEMPTION_CARD, PASSING_CARD };
enum ElementType {PATH, WALL, FAKE_WALL };
enum RobotType { C=0, S, W, SW };

class MapElement {
    friend class TestStudyInPink;
protected:
    ElementType type;
public:
    MapElement(ElementType in_type){
        type = in_type;
    }
    virtual ~MapElement();
    virtual ElementType getType() const{
        return type;
    }
};


class Path : public MapElement {
    friend class TestStudyInPink;
public:
    Path() : MapElement(ElementType::PATH) {}
    virtual ~Path() {}
};

class Wall : public MapElement {
    friend class TestStudyInPink;
public:
    Wall() : MapElement(ElementType::WALL) {}
    virtual ~Wall() {}
};

class FakeWall : public MapElement {
    friend class TestStudyInPink;
private:
    int req_exp;
public:
    FakeWall(int req_exp) : MapElement(ElementType::FAKE_WALL), req_exp(req_exp) {}
    virtual ~FakeWall() {}
    int getReqExp() const {
        return req_exp;
    }
};

class Map {
    friend class TestStudyInPink;
private:
    int num_rows, num_cols;
	MapElement*** map;
public:
    Map(int num_rows, int num_cols, int num_walls, Position * array_walls, int num_fake_walls, Position * array_fake_walls);
    
    ~Map();
    
    bool isValid ( const Position & pos , MovingObject * mv_obj );
};

class Position {
    friend class TestStudyInPink;
private:
    int r, c;
public:
    static const Position npos;
    
    Position();

    Position(int r, int c);

    Position(const string & str_pos);
    
    int manhattanDistance(const Position& other) const;

    int getRow() const;

    int getCol() const;

    void setRow(int r);

    void setCol(int c);

    bool operator==(const Position& other) const;

    string str() const;

    bool isEqual(int in_r, int in_c) const;
    
	~Position();
};


class MovingObject {
    friend class TestStudyInPink;
protected:
    int index;
    Position pos;
    Map * map;
    string name;
public:
    MovingObject(int index, const Position pos, Map * map, const string & name="")
    : index(index), pos(pos), map(map), name(name) {}
    	
    virtual ~MovingObject();
    virtual Position getNextPosition() = 0;
    Position getCurrentPosition() const;
    Position getPos();
    virtual void move() = 0;
    virtual string str() const = 0;
    string getName();
};

class Character : public MovingObject{
    friend class TestStudyInPink;
protected:
    int exp;
    int hp;
public:
    Character(int index, const Position pos, Map * map, const string & name="", int exp = 0, int hp = 0);
    	
    virtual ~Character();
    virtual Position getNextPosition() = 0;
    virtual void move() = 0;
    virtual string str() const = 0;
    int getExp() const;
    int getHp() const;
    void setExp(int exp);
    void setHp(int hp);
};

class Sherlock : public Character {
    friend class TestStudyInPink;
private:
    int hp;
    int exp;
    string moving_rule;
    int moving_index;
    BaseBag* basebag;
public:
    Sherlock(int index, const string & moving_rule, const Position & init_pos, Map * map, int init_hp, int init_exp);
        
    Position getNextPosition();
    
    bool meet(RobotS* robotS);
    bool meet(RobotC* robotC);
    bool meet(RobotW* robotW);
    bool meet(RobotSW* robotSW);
    
    void move();
    
    string str() const;
    
    BaseBag* getBag();
    
    
    ~Sherlock();
};

class Watson : public Character {
    friend class TestStudyInPink;
private:
    int hp;
    int exp;
    string moving_rule;
    int moving_index;
    BaseBag* basebag;
public:
    Watson(int index, const string & moving_rule, const Position & init_pos, Map * map, int init_hp, int init_exp);
    
    Position getNextPosition();
    
    bool meet(RobotS* robotS);
    bool meet(RobotC* robotC);
    bool meet(RobotW* robotW);
    bool meet(RobotSW* robotSW);
    void meet(Sherlock* sherlock);
    
    void move();
    
    string str() const;
    
    BaseBag* getBag();
    
    ~Watson();
};

class Criminal : public Character {
    friend class TestStudyInPink;
private:
    Sherlock* sherlock;
    Watson* watson;
public:
    int move_count;
    
    Criminal(int index, const Position & init_pos, Map * map, Sherlock * sherlock, Watson * watson);
    
    Position getNextPosition();
    
    void move();
    
    string str() const;
    
    ~Criminal();
};

class ArrayMovingObject {
    friend class TestStudyInPink;
private:
    int count;
    int capacity;
    MovingObject ** arr_mv_objs;

public:
    ArrayMovingObject(int capacity);
    void checkMeet(int index);
    ~ArrayMovingObject();
    bool isFull() const;
    bool add(MovingObject * mv_obj);
    void remove(int index);
    MovingObject * get(int index) const;
    int size() const; // return current number of elements in the array
    string str() const;
};

class Configuration {
    friend class TestStudyInPink;
    friend class StudyPinkProgram;

private:
    int map_num_rows;
    int map_num_cols;
    int max_num_moving_objects;

    int num_walls;
    Position* arr_walls;

    int num_fake_walls;
    Position* arr_fake_walls;

    string sherlock_moving_rule;
    Position sherlock_init_pos;
    int sherlock_init_hp;
    int sherlock_init_exp;

    string watson_moving_rule;
    Position watson_init_pos;
    int watson_init_hp;
    int watson_init_exp;

    Position criminal_init_pos;

    int num_steps;

    // H�m h? tr? parse danh s�ch Position t? chu?i d?ng "[(r1,c1);(r2,c2);...]"
    bool parsePositionList(const string& s, Position*& arr, int& count);

    // H�m parse 1 v? tr� d?ng "(r,c)"
    bool parsePosition(const string& s, Position& pos);

public:
    Configuration(const string & filepath);
    ~Configuration();
    string str() const;
};

// // Robot, BaseItem, BaseBag,...
class Robot : public MovingObject{
    friend class TestStudyInPink;
public:
    Robot(int index, const Position pos, Map * map, const string & name="");
    
    virtual ~Robot();
    virtual Position getNextPosition() = 0;
    virtual void move() = 0;
    virtual string str() const = 0;
    static Robot* create(int index, Map* map, Criminal* criminal, Sherlock* sherlock, Watson* watson);
};



class RobotC : public Robot {
    friend class TestStudyInPink;
private:
    BaseItem * item;
    RobotType robot_type;
    Criminal* criminal;
    
public:
    RobotC ( int index , const Position & init_pos , Map * map , Criminal *criminal );
    
    Position getNextPosition();
    
    int getDistance(Sherlock* sherlock);
    
    int getDistance(Watson * watson);
    
    void move();
    
    string str() const;
    
    ~RobotC();
};

class RobotS : public Robot {
    friend class TestStudyInPink;
private:
    BaseItem * item;
    RobotType robot_type;
    Criminal* criminal;
    Sherlock* sherlock;
public:
    RobotS ( int index , const Position & init_pos , Map * map , Criminal * criminal , Sherlock * sherlock );
    
    Position getNextPosition();
    
    int getDistance() const;
    
    void move();
    
    string str() const;
    
    ~RobotS();
};

class RobotW : public Robot {
    friend class TestStudyInPink;
private:
    BaseItem * item;
    RobotType robot_type;
    Criminal* criminal;
    Watson * watson;
public:
    RobotW ( int index , const Position & init_pos , Map * map , Criminal * criminal , Watson * watson );
    
    Position getNextPosition();
    
    int getDistance() const;
    
    void move();
    
    string str() const;
    
    ~RobotW();
};

class RobotSW : public Robot {
    friend class TestStudyInPink;
private:
    BaseItem * item;
    RobotType robot_type;
    Criminal* criminal;
    Sherlock* sherlock;
    Watson* watson;
public:
    RobotSW ( int index , const Position & init_pos , Map * map , Criminal * criminal , Sherlock * sherlock , Watson * watson );
    
    Position getNextPosition();
    
    int getDistance() const;
    
    void move();
    
    string str() const;
    
    ~RobotSW();
};

class BaseItem{
    friend class TestStudyInPink;
public:
    string name;
    BaseItem(string name);
    virtual bool canUse ( Character * obj , Robot * robot ) = 0;
    virtual void use ( Character * obj , Robot * robot ) = 0;
    virtual ItemType getType() = 0;
    virtual ~BaseItem();
};

BaseItem* createItemAtPosition(const Position& pos);

//MagicBook, EnergyDrink, FirstAid, ExcemptionCard, PassingCard
class MagicBook : public BaseItem{
    friend class TestStudyInPink;
public:
    MagicBook();
    bool canUse ( Character * obj , Robot * robot );
    void use ( Character * obj , Robot * robot );
    ItemType getType();
};

class EnergyDrink : public BaseItem{
    friend class TestStudyInPink;
public:
    EnergyDrink();
    bool canUse ( Character * obj , Robot * robot );
    void use ( Character * obj , Robot * robot );
    ItemType getType();
    
};

class FirstAid : public BaseItem{
    friend class TestStudyInPink;
public:
    FirstAid();
    bool canUse ( Character * obj , Robot * robot );
    void use ( Character * obj , Robot * robot );
    ItemType getType();
};

class ExcemptionCard : public BaseItem{
    friend class TestStudyInPink;
public:
    ExcemptionCard();
    bool canUse ( Character * obj , Robot * robot );
    void use ( Character * obj , Robot * robot );
    ItemType getType();
};

class PassingCard : public BaseItem{
    friend class TestStudyInPink;
private:
    string challenge;
public:
    PassingCard(string challenge);
    bool canUse ( Character * obj , Robot * robot );
    void use ( Character * obj , Robot * robot );
    ItemType getType();
};

class BaseBag {
    friend class TestStudyInPink;
protected:
    struct Node {
        BaseItem* item;
        Node* next;

        Node(BaseItem* item, Node* next = nullptr) : item(item), next(next) {}
    };

    Character* obj;
    Node* head;
    int size;
    int capacity;

public:
    BaseBag(Character* obj, int capacity);

    virtual ~BaseBag();

    virtual bool insert(BaseItem* item);

    virtual BaseItem* get();

    virtual BaseItem* get(ItemType itemType);
    
    bool checkItem(ItemType itemType);

    virtual string str() const;
};

class SherlockBag : public BaseBag {
    friend class TestStudyInPink;
public:
    SherlockBag(Sherlock * sherlock);
    
    bool insert(BaseItem* item);

    BaseItem* get();

    BaseItem* get(ItemType itemType);

    string str() const;
    
    ~SherlockBag();
};

class WatsonBag : public BaseBag {
    friend class TestStudyInPink;
public:
    WatsonBag(Watson * watson);
    bool insert(BaseItem* item);

    BaseItem* get();

    BaseItem* get(ItemType itemType);

    string str() const;
    
    ~WatsonBag();
};


class StudyPinkProgram {
    friend class TestStudyInPink;
private:
    // Sample attributes
    Configuration * config;
    
    Sherlock * sherlock;
    Watson * watson;
    Criminal * criminal;
    
    Map * map;
    ArrayMovingObject * arr_mv_objs;


public:
    StudyPinkProgram(const string & config_file_path);

    bool isStop() const;

    void printResult() const {
        if (sherlock->getCurrentPosition() == criminal->getCurrentPosition()) {
            cout << "Sherlock caught the criminal" << endl;
        }
        else if (watson->getCurrentPosition() == criminal->getCurrentPosition()) {
            cout << "Watson caught the criminal" << endl;
        }
        else {
            cout << "The criminal escaped" << endl;
        }
    }

    void printStep(int si) const {
        cout << "Step: " << setw(4) << setfill('0') << si
            << "--"
            << sherlock->str() << "--|--" << watson->str() << "--|--" << criminal->str() << "--|--" << "Number of obj:" << arr_mv_objs->size() << endl;
    }

    void run(bool verbose) {
    for (int istep = 0; istep < config->num_steps; ++istep) {
        
        // Lưu size ban đầu để Robot mới sinh ra không được move ngay trong turn này
        int current_size = arr_mv_objs->size(); 
        
        for (int i = 0; i < current_size; ++i) {
            
            // Lấy đối tượng ra xử lý
            MovingObject* obj = arr_mv_objs->get(i);
            if(obj == nullptr) continue; // Phòng hờ

            obj->move();
            
            // Kiểm tra va chạm
            // Lưu ý: checkMeet có thể gọi remove(), làm thay đổi current_size và vị trí các phần tử
            // Tuy nhiên, logic xử lý index khi remove trong vòng lặp khá phức tạp.
            // Để đơn giản cho bài này, nếu remove(i), các phần tử sau dồn lên.
            // Bạn cần check xem obj có bị xóa không.
            
            bool is_criminal = (dynamic_cast<Criminal*>(obj) != nullptr);
            
            arr_mv_objs->checkMeet(i); 

            // Sau khi checkMeet, nếu index i bị xóa (thay thế bởi thằng khác), ta cần xử lý lại index i?
            // Nhưng checkMeet của bạn đang duyệt cả mảng để check va chạm với i.
            // Nếu i bị remove trong checkMeet, đối tượng tại i thay đổi.
            
            // Logic sinh Robot
            if (is_criminal) { // Dùng biến bool check từ trước vì obj có thể đã bị delete nếu logic game cho phép giết criminal
                 Criminal* crim = dynamic_cast<Criminal*>(arr_mv_objs->get(i)); 
                 // Cần get lại vì pointer cũ có thể không an toàn nếu logic phức tạp
                 if(crim){
                     Robot* robot = Robot::create(arr_mv_objs->size(), map, crim, sherlock, watson);
                     if (robot != nullptr) {
                         arr_mv_objs->add(robot); // Add vào cuối, không ảnh hưởng vòng lặp hiện tại do đã chốt current_size
                     }
                 }
            }

            if (isStop()) {
                printStep(istep);
                return; // Dùng return hoặc break nhưng phải thoát cả vòng lặp ngoài
            }
            
            if (verbose) {
                printStep(istep);
            }
        }
    }
    printResult();
}

    ~StudyPinkProgram();
};

////////////////////////////////////////////////
/// END OF STUDENT'S ANSWER
////////////////////////////////////////////////
#endif /* _H_STUDY_IN_PINK_2_H_ */
