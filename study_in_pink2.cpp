#include "study_in_pink2.h"
#include <iostream>
#include "main.h"
using namespace std;

MapElement::~MapElement(){}
//=================Class Position=================

Map::Map(int num_rows, int num_cols, int num_walls, Position * array_walls, int num_fake_walls, Position * array_fake_walls) : num_rows(num_rows), num_cols(num_cols){
    map = new MapElement**[num_rows];  
        for (int i = 0; i < num_rows; ++i) {
            map[i] = new MapElement*[num_cols];  
            for (int j = 0; j < num_cols; ++j) {
                map[i][j] = new Path(); 
            }
        }
                // Ghi d� v? tr� c� Wall
        for (int i = 0; i < num_walls; ++i) {
            int r = array_walls[i].getRow();
            int c = array_walls[i].getCol();
            delete map[r][c];                 
            map[r][c] = new Wall();
        }
        
        // Ghi d� v? tr� c� FakeWall (v� d? req_exp = 10)
        for (int i = 0; i < num_fake_walls; ++i) {
            int r = array_fake_walls[i].getRow();
            int c = array_fake_walls[i].getCol();
            delete map[r][c];
            map[r][c] = new FakeWall(10);  
        }
}

bool Map::isValid ( const Position & pos , MovingObject * mv_obj ) {
        int row = pos.getRow();
        int col = pos.getCol();

        if (row < 0 || col < 0 || row >= num_rows || col >= num_cols) return false;
        if (map[row][col]->getType() == ElementType::WALL) return false;
        if (mv_obj->getName() == "Sherlock" || mv_obj->getName() == "Watson" ) {
        MapElement* cell = map[row][col];
        ElementType type = cell->getType();

        if (type == ElementType::FAKE_WALL) {
            FakeWall* fw = dynamic_cast<FakeWall*>(cell);
            if (fw && mv_obj->getName() == "Sherlock") {
                Sherlock* sh = dynamic_cast<Sherlock*>(mv_obj);
                if (sh && sh->getExp() <= fw->getReqExp()) return false;
            }
            if (fw && mv_obj->getName() == "Watson") {
                Watson* sh = dynamic_cast<Watson*>(mv_obj);
                if (sh && sh->getExp() <= fw->getReqExp()) return false;
            }
        }
    }

    return true;
}

Map::~Map() {
    for (int i = 0; i < num_rows; ++i) {
        for (int j = 0; j < num_cols; ++j) {
            delete map[i][j];  
        }
        delete[] map[i];    
    delete[] map;    
    }        
}

//================Class Position================

const Position Position::npos = Position(-1, -1);

Position::Position() : r(0), c(0) {}

Position::Position(int r, int c){
    	this->r = r;
    	this->c = c;
}
Position::Position(const string & str_pos){
    int num = 0;
        bool reading_number = false;
        bool found_first = false;

        for (char ch : str_pos) {
            if (std::isdigit(ch)) {
                num = num * 10 + (ch - '0');
                reading_number = true;
            } else if (reading_number) {
                if (!found_first) {
                    r = num;
                    found_first = true;
                } else {
                    c = num;
                    break;  
                }
                num = 0;
                reading_number = false;
            }
        }

        if (reading_number && !found_first)
            r = num;
        else if (reading_number)
            c = num;
}

int Position::getRow() const { 
    	return this->r;
}

int Position::getCol() const {
		return this->c;
}

void Position::setRow(int r) {
    	this->r = r;
}

void Position::setCol(int c) {
    	this->c = c;
}

int Position::manhattanDistance(const Position& other) const {
    return abs(r - other.r) + abs(c - other.c);
}

bool Position::operator==(const Position& other) const {
        return r == other.r && c == other.c;
}

string Position::str() const {
    	string result = "(" + std::to_string(r) + "," + std::to_string(c) + ")";
    	return result;
}

bool Position::isEqual(int in_r, int in_c) const {
    	if(in_r == r && in_c == c) return true;
    	return false;
}

Position::~Position() {}
//================Class MovingObject================

string MovingObject::getName(){
    return this->name;
}
Position MovingObject::getCurrentPosition() const {
		return pos;
}
Position MovingObject::getPos(){
    return pos;
}
MovingObject::~MovingObject() {}

//================Class Character================
Character::Character(int index,
                     const Position pos,
                     Map* map,
                     const std::string& name,
                     int exp, int hp)
  : MovingObject(index, pos, map, name), hp(hp), exp(exp){}

int Character::getExp() const{
    return exp; 
}
int Character::getHp() const{
    return hp;
}

void Character::setExp(int exp){
    this->exp = exp;
}

void Character::setHp(int hp){
    this->hp = hp;
}

Character::~Character() {}

//================Class Robot================
Robot::Robot(int index,
                     const Position pos,
                     Map* map,
                     const std::string& name)
  : MovingObject(index, pos, map, name){}
Robot* Robot::create(int index, Map* map, Criminal* criminal, Sherlock* sherlock, Watson* watson){
    Position pos = criminal->getCurrentPosition();
    int count = criminal->move_count;
    
    if(count % 3 == 0 && count < 4){
        return new RobotC(index, pos, map, criminal);
    }
    else if(count % 3 == 0){
        int distS = abs(pos.getRow() - sherlock->getCurrentPosition().getRow()) + abs(pos.getCol() - sherlock->getCurrentPosition().getCol());
		int distW = abs(pos.getRow() - watson->getCurrentPosition().getRow()) + abs(pos.getCol() - watson->getCurrentPosition().getCol());

		if (distS < distW) {
			return new RobotS(index, pos, map, criminal, sherlock);
		}
		else if (distW < distS) {
			return new RobotW(index, pos, map, criminal, watson);
		}
		else {
			return new RobotSW(index, pos, map, criminal, sherlock, watson);
		}
    }
    return nullptr;
}
// �?nh nghia destructor
Robot::~Robot() {}

//================Class Sherlock================

Sherlock::Sherlock(int index, const string & moving_rule, const Position & init_pos, Map * map, int init_hp, int init_exp): 
    Character(index, init_pos, map, "Sherlock", init_exp, init_hp),  
    hp((init_hp > 500) ? 500 : ((init_hp < 0) ? 0 : init_hp)),
    exp((init_exp > 900) ? 900 : ((init_exp < 0) ? 0 : init_exp)),
    moving_rule(moving_rule),
    moving_index(0) {
        basebag = new SherlockBag(this);
    };

Position Sherlock::getNextPosition() {
        if (moving_rule.empty()) return Position::npos;
        
        char dir = moving_rule[moving_index];

        this->moving_index = (moving_index + 1) % moving_rule.size();
        
        Position next = getCurrentPosition();

        if(dir == 'L') next.setCol(next.getCol() - 1);
        else if(dir == 'R') next.setCol(next.getCol() + 1);
        else if(dir == 'U') next.setRow(next.getRow() - 1);
        else if(dir == 'D') next.setRow(next.getRow() + 1);

        if (map && map->isValid(next, this)) {
            return next;
        }
        return Position::npos;
}

void Sherlock::move(){
    Position test_pos = getNextPosition();
    if (!test_pos.isEqual(Position::npos.getRow(), Position::npos.getCol()) && hp > 0 && exp > 0) {
    pos = test_pos;
    }
}

BaseBag* Sherlock::getBag(){
    return basebag;
}

string Sherlock::str() const {
    string oss = "";
        oss = "Sherlock[index=" + to_string(index)
            + ";pos=" + pos.str()
            + "]" + ";Hp=" + to_string(getHp()) + ";Exp=" + to_string(getExp());
        return oss;
}

Sherlock::~Sherlock() {
    delete basebag;
}

//================Class Watson================

Watson::Watson(int index, const string & moving_rule, const Position & init_pos, Map * map, int init_hp, int init_exp): 
    Character(index, init_pos, map, "Watson", init_exp, init_hp),  
    hp((init_hp > 500) ? 500 : ((init_hp < 0) ? 0 : init_hp)),
    exp((init_exp > 900) ? 900 : ((init_exp < 0) ? 0 : init_exp)),
    moving_rule(moving_rule),
    moving_index(0) {
        basebag = new WatsonBag(this);
    };
          
Position Watson::getNextPosition() {
        if (moving_rule.empty()) return Position::npos;
        
        char dir = moving_rule[moving_index];
        
        moving_index = (moving_index + 1) % moving_rule.size();
        
        Position next = getCurrentPosition();
        
        if(dir == 'L') next.setCol(next.getCol() - 1);
        else if(dir == 'R') next.setCol(next.getCol() + 1);
        else if(dir == 'U') next.setRow(next.getRow() - 1);
        else if(dir == 'D') next.setRow(next.getRow() + 1);
        
        if (map && map->isValid(next, this)) {
            return next;
        }
        return Position::npos;
}

BaseBag* Watson::getBag(){
    return basebag;
}

void Watson::move(){
    if ((getNextPosition().getRow() != -1 && getNextPosition().getCol() != -1)  && hp > 0 && exp > 0) {
    pos = getNextPosition();
    }
}

string Watson::str() const{
    string oss = "";
        oss = "Watson[index=" + to_string(index)
            + ";pos=" + pos.str()
            + "]" + to_string(getHp()) + ";Exp=" + to_string(getExp());
        return oss;
}

Watson::~Watson() {
    delete basebag;
}

//================Class Criminal================

Criminal::Criminal(int index, const Position & init_pos, Map * map, Sherlock * sherlock, Watson * watson): 
          Character(index, init_pos, map, "Criminal"),  
          sherlock(sherlock), watson(watson), move_count(0) {};

Position Criminal::getNextPosition() {
    int crim_r = pos.getRow();
    int crim_c = pos.getCol();

    int sher_r = sherlock->getPos().getRow();
    int sher_c = sherlock->getPos().getCol();

    int wat_r = watson->getPos().getRow();
    int wat_c = watson->getPos().getCol();

    // V? tr� ban d?u (d?ng y�n)
    Position oldPos = pos;
    Position bestPos = pos;
    int maxDist = abs(crim_r - sher_r) + abs(crim_c - sher_c)
                + abs(crim_r - wat_r) + abs(crim_c - wat_c);

    // Tru?ng h?p "U" - Uu ti�n cao nh?t
    Position posU(crim_r - 1, crim_c);
    if (map && map->isValid(posU, this)) {
        int dist = abs(posU.getRow() - sher_r) + abs(posU.getCol() - sher_c)
                 + abs(posU.getRow() - wat_r) + abs(posU.getCol() - wat_c);
        if (dist > maxDist || (dist == maxDist && bestPos == pos)) {
            maxDist = dist;
            bestPos = posU;
        }
    }

    // Tru?ng h?p "L"
    Position posL(crim_r, crim_c - 1);
    if (map && map->isValid(posL, this)) {
        int dist = abs(posL.getRow() - sher_r) + abs(posL.getCol() - sher_c)
                 + abs(posL.getRow() - wat_r) + abs(posL.getCol() - wat_c);
        if (dist > maxDist || (dist == maxDist && bestPos == pos)) {
            maxDist = dist;
            bestPos = posL;
        }
    }

    // Tru?ng h?p "D"
    Position posD(crim_r + 1, crim_c);
    if (map && map->isValid(posD, this)) {
        int dist = abs(posD.getRow() - sher_r) + abs(posD.getCol() - sher_c)
                 + abs(posD.getRow() - wat_r) + abs(posD.getCol() - wat_c);
        if (dist > maxDist || (dist == maxDist && bestPos == pos)) {
            maxDist = dist;
            bestPos = posD;
        }
    }

    // Tru?ng h?p "R" - Uu ti�n th?p nh?t
    Position posR(crim_r, crim_c + 1);
    if (map && map->isValid(posR, this)) {
        int dist = abs(posR.getRow() - sher_r) + abs(posR.getCol() - sher_c)
                 + abs(posR.getRow() - wat_r) + abs(posR.getCol() - wat_c);
        if (dist > maxDist || (dist == maxDist && bestPos == pos)) {
            maxDist = dist;
            bestPos = posR;
        }
    }
    
    return bestPos;
}


void Criminal::move(){
    if(!(getNextPosition() == pos)){
        pos = getNextPosition();
        move_count++;
    }
}


string Criminal::str() const{
    string oss = "";
        oss = "Criminal[index=" + to_string(index)
            + ";pos=" + pos.str() + "]";
        return oss;
}

Criminal::~Criminal(){}

//================Class ArrayMovingObject================
ArrayMovingObject::ArrayMovingObject(int capacity) {
    this->capacity = capacity;
    this->count = 0;
    this->arr_mv_objs = new MovingObject*[capacity]; // c?p ph�t m?ng con tr?
    for (int i = 0; i < capacity; ++i) {
        arr_mv_objs[i] = nullptr; // Kh?i t?o nullptr
    }
}

void ArrayMovingObject::remove(int index) {
    if (index < 0 || index >= count) return;

    delete arr_mv_objs[index];           // Gi?i ph�ng b? nh?
    arr_mv_objs[index] = nullptr;

    // D?i c�c ph?n t? ph�a sau v? tru?c
    for (int i = index; i < count - 1; ++i) {
        arr_mv_objs[i] = arr_mv_objs[i + 1];
    }

    arr_mv_objs[count - 1] = nullptr;    // Clear ph?n t? cu?i
    --count;
}

void ArrayMovingObject::checkMeet(int index) {
    for (int i = 0; i < count; i++) {
        if (i == index) continue;

        if (!(arr_mv_objs[i]->getCurrentPosition() == arr_mv_objs[index]->getCurrentPosition()))
            continue;

        cout << "[DEBUG] -> G?p nhau t?i v? tr�: " << arr_mv_objs[i]->getCurrentPosition().str() << endl;

        // A g?p B
        MovingObject* A = arr_mv_objs[index];
        MovingObject* B = arr_mv_objs[i];

        cout << "[DEBUG] -> A: " << A->getName() << " - B: " << B->getName() << endl;

        // Sherlock g?p d?i tu?ng kh�c
        if (Sherlock* sherlock = dynamic_cast<Sherlock*>(A)) {
            bool killed = false;

            if (RobotC* robotC = dynamic_cast<RobotC*>(B)) {
                killed = sherlock->meet(robotC);
                cout << "[DEBUG] Sherlock g?p RobotC - meet tr? v?: " << killed << endl;
            }
            else if (RobotS* robotS = dynamic_cast<RobotS*>(B)) {
                killed = sherlock->meet(robotS);
                cout << "[DEBUG] Sherlock g?p RobotS - meet tr? v?: " << killed << endl;
            }
            else if (RobotW* robotW = dynamic_cast<RobotW*>(B)) {
                killed = sherlock->meet(robotW);
                cout << "[DEBUG] Sherlock g?p RobotW - meet tr? v?: " << killed << endl;
            }
            else if (RobotSW* robotSW = dynamic_cast<RobotSW*>(B)) {
                killed = sherlock->meet(robotSW);
                cout << "[DEBUG] Sherlock g?p RobotSW - meet tr? v?: " << killed << endl;
            }
            else if (Watson* watson = dynamic_cast<Watson*>(B)) {
                watson->meet(sherlock);
                cout << "[DEBUG] Sherlock g?p Watson (kh�ng xo�)\n";
            }

            if (killed) {
                cout << "[DEBUG] --> Sherlock ti�u di?t " << B->getName() << ", g?i remove(" << i << ")\n";
                remove(i);
                i--;
            }
        }

        // Watson g?p d?i tu?ng kh�c
        else if (Watson* watson = dynamic_cast<Watson*>(A)) {
            bool killed = false;

            if (RobotC* robotC = dynamic_cast<RobotC*>(B)) {
                killed = watson->meet(robotC);
                cout << "[DEBUG] Watson g?p RobotC - meet tr? v?: " << killed << endl;
            }
            else if (RobotS* robotS = dynamic_cast<RobotS*>(B)) {
                killed = watson->meet(robotS);
                cout << "[DEBUG] Watson g?p RobotS - meet tr? v?: " << killed << endl;
            }
            else if (RobotW* robotW = dynamic_cast<RobotW*>(B)) {
                killed = watson->meet(robotW);
                cout << "[DEBUG] Watson g?p RobotW - meet tr? v?: " << killed << endl;
            }
            else if (RobotSW* robotSW = dynamic_cast<RobotSW*>(B)) {
                killed = watson->meet(robotSW);
                cout << "[DEBUG] Watson g?p RobotSW - meet tr? v?: " << killed << endl;
            }
            else if (Sherlock* sherlock = dynamic_cast<Sherlock*>(B)) {
                watson->meet(sherlock);
                cout << "[DEBUG] Watson g?p Sherlock (kh�ng xo�)\n";
            }

            if (killed) {
                cout << "[DEBUG] --> Watson ti�u di?t " << B->getName() << ", g?i remove(" << i << ")\n";
                remove(i);
                i--;
            }
        }

        // Tru?ng h?p kh�c: A l� robot g?p Sherlock ho?c Watson
        else {
            string robotType = A->getName();
            bool removed = false;

            if (RobotC* robot = dynamic_cast<RobotC*>(A)) {
                if (Sherlock* sherlock = dynamic_cast<Sherlock*>(B)) {
                    if (sherlock->meet(robot)) {
                        cout << "[DEBUG] RobotC b? Sherlock ti�u di?t\n";
                        remove(index);
                        removed = true;
                    }
                } else if (Watson* watson = dynamic_cast<Watson*>(B)) {
                    if (watson->meet(robot)) {
                        cout << "[DEBUG] RobotC b? Watson ti�u di?t\n";
                        remove(index);
                        removed = true;
                    }
                }
            }
            else if (RobotS* robot = dynamic_cast<RobotS*>(A)) {
                if (Sherlock* sherlock = dynamic_cast<Sherlock*>(B)) {
                    if (sherlock->meet(robot)) {
                        cout << "[DEBUG] RobotS b? Sherlock ti�u di?t\n";
                        remove(index);
                        removed = true;
                    }
                } else if (Watson* watson = dynamic_cast<Watson*>(B)) {
                    if (watson->meet(robot)) {
                        cout << "[DEBUG] RobotS b? Watson ti�u di?t\n";
                        remove(index);
                        removed = true;
                    }
                }
            }
            else if (RobotW* robot = dynamic_cast<RobotW*>(A)) {
                if (Sherlock* sherlock = dynamic_cast<Sherlock*>(B)) {
                    if (sherlock->meet(robot)) {
                        cout << "[DEBUG] RobotW b? Sherlock ti�u di?t\n";
                        remove(index);
                        removed = true;
                    }
                } else if (Watson* watson = dynamic_cast<Watson*>(B)) {
                    if (watson->meet(robot)) {
                        cout << "[DEBUG] RobotW b? Watson ti�u di?t\n";
                        remove(index);
                        removed = true;
                    }
                }
            }
            else if (RobotSW* robot = dynamic_cast<RobotSW*>(A)) {
                if (Sherlock* sherlock = dynamic_cast<Sherlock*>(B)) {
                    if (sherlock->meet(robot)) {
                        cout << "[DEBUG] RobotSW b? Sherlock ti�u di?t\n";
                        remove(index);
                        removed = true;
                    }
                } else if (Watson* watson = dynamic_cast<Watson*>(B)) {
                    if (watson->meet(robot)) {
                        cout << "[DEBUG] RobotSW b? Watson ti�u di?t\n";
                        remove(index);
                        removed = true;
                    }
                }
            }

            if (removed) break;
        }
    }
}



bool Sherlock::meet(RobotS* robotS){
    bool passedChallenge = false;
    
    if (exp > 400) {
		passedChallenge = true;
	}
	else if(!passedChallenge && getHp() % 2 == 1 && getBag()->checkItem(EXCEMPTION_CARD)){
	    getBag()->get(EXCEMPTION_CARD);
	    passedChallenge = true;
	}
	else {
		setExp(int(exp * 0.9 + 0.99));
	}
	
	if(passedChallenge){
	    BaseItem* reward = createItemAtPosition(getCurrentPosition());
	    if(reward != nullptr){
	        if (!getBag()->insert(reward)) {
                delete reward;
            }
	        if(reward->canUse(this, nullptr) && reward->getType() != EXCEMPTION_CARD && reward->getType() != PASSING_CARD){
	            reward->use(this, nullptr);
	            ItemType item = reward->getType();
	            getBag()->get(item);
	        }
	    }
	}
	if(passedChallenge) return true;
	return false;
}

bool Sherlock::meet(RobotW* robotW){
    BaseItem* reward = createItemAtPosition(getCurrentPosition());
    if(reward != nullptr){
        if (!getBag()->insert(reward)) {
                delete reward;
            }
        if(reward->canUse(this, nullptr) && reward->getType() != EXCEMPTION_CARD && reward->getType() != PASSING_CARD){
            reward->use(this, nullptr);
            ItemType item = reward->getType();
            getBag()->get(item);
        }
    }
    return false;
}

bool Sherlock::meet(RobotSW* robotSW){
    bool passedChallenge = false;
    
    if (exp > 300 && hp > 335) {
		passedChallenge = true;
	}
	else if(!passedChallenge && getHp() % 2 == 1 && getBag()->checkItem(EXCEMPTION_CARD)){
	    getBag()->get(EXCEMPTION_CARD);
	    passedChallenge = true;
	}
	else {
		setExp(int(exp * 0.85));
		setHp(int(hp * 0.85));
	}
	
	if(passedChallenge){
	    BaseItem* reward = createItemAtPosition(getCurrentPosition());
	    if(reward != nullptr){
	        if (!getBag()->insert(reward)) {
                delete reward;
            }
	        if(reward->canUse(this, nullptr) && reward->getType() != EXCEMPTION_CARD && reward->getType() != PASSING_CARD){
	            reward->use(this, nullptr);
	            ItemType item = reward->getType();
	            getBag()->get(item);
	        }
	    }
	}
	if(passedChallenge) return true;
	return false;
}

bool Sherlock::meet(RobotC* robotC){
    bool passedChallenge = false;
    
    if (exp > 500) {
		passedChallenge = true;
	}
	else if(!passedChallenge && getHp() % 2 == 1 && getBag()->checkItem(EXCEMPTION_CARD)){
	    getBag()->get(EXCEMPTION_CARD);
	    passedChallenge = true;
	}
	
	if(!passedChallenge){
	    BaseItem* reward = createItemAtPosition(getCurrentPosition());
	    if(reward != nullptr){
	        if (!getBag()->insert(reward)) {
                delete reward;
            }
	        if(reward->canUse(this, nullptr) && reward->getType() != EXCEMPTION_CARD && reward->getType() != PASSING_CARD){
	            reward->use(this, nullptr);
	            ItemType item = reward->getType();
	            getBag()->get(item);
	        }
	    }
	}
	if(passedChallenge) return true;
	return false;
}

bool Watson::meet(RobotS* robotS){
    return false; 
}

bool Watson::meet(RobotW* robotW){
    bool passedChallenge = false;
    
    if (exp > 350) {
		passedChallenge = true;
	}
	else if(!passedChallenge && getHp() % 2 == 0 && getBag()->checkItem(PASSING_CARD)){
	    getBag()->get(PASSING_CARD);
	    passedChallenge = true;
	}
	else {
		setHp(int(hp * 0.95));
	}
	
	if(passedChallenge){
	    BaseItem* reward = createItemAtPosition(getCurrentPosition());
	    if(reward != nullptr){
	        if (!getBag()->insert(reward)) {
                delete reward;
            }
	        if(reward->canUse(this, nullptr) && reward->getType() != EXCEMPTION_CARD && reward->getType() != PASSING_CARD){
	            reward->use(this, nullptr);
	            ItemType item = reward->getType();
	            getBag()->get(item);
	        }
	    }
	}
	
	if(passedChallenge) return true;
	return false;
}

bool Watson::meet(RobotSW* robotSW){
    bool passedChallenge = false;
    
    if (exp > 600 && hp > 165) {
		passedChallenge = true;
	}
	else if(!passedChallenge && getHp() % 2 == 0 && getBag()->checkItem(PASSING_CARD)){
	    getBag()->get(PASSING_CARD);
	    passedChallenge = true;
	}
	else {
		setHp(int(hp * 0.85));
		setExp(int(exp * 0.85));
	}
	
	if(passedChallenge){
	    BaseItem* reward = createItemAtPosition(getCurrentPosition());
	    if(reward != nullptr){
	        if (!getBag()->insert(reward)) {
                delete reward;
            }
	        if(reward->canUse(this, nullptr) && reward->getType() != EXCEMPTION_CARD && reward->getType() != PASSING_CARD){
	            reward->use(this, nullptr);
	            ItemType item = reward->getType();
	            getBag()->get(item);
	        }
	    }
	}
	if(passedChallenge) return true;
	return false;
}

bool Watson::meet(RobotC* robotC){
    
    BaseItem* reward = createItemAtPosition(getCurrentPosition());
    if(reward != nullptr){
        if (!getBag()->insert(reward)) {
            delete reward;
            return false; 
        }
        if(reward->canUse(this, nullptr) && reward->getType() != EXCEMPTION_CARD && reward->getType() != PASSING_CARD){
            reward->use(this, nullptr);
            ItemType item = reward->getType();
            getBag()->get(item);
        }
    }
	return true;
}

void Watson::meet(Sherlock* sherlock){
    while(getBag()->checkItem(EXCEMPTION_CARD) || sherlock->getBag()->checkItem(PASSING_CARD)){
        if(getBag()->checkItem(EXCEMPTION_CARD)){
            BaseItem* item = getBag()->get(EXCEMPTION_CARD);
            getBag()->insert(item);
        }
        if(sherlock->getBag()->checkItem(PASSING_CARD)){
            BaseItem* item = getBag()->get(PASSING_CARD);
            getBag()->insert(item);
        }
    }
}

bool ArrayMovingObject::add(MovingObject * mv_obj){

    for (int i = 0; i < capacity; ++i) {
        if (arr_mv_objs[i] == nullptr) {
            arr_mv_objs[i] = mv_obj;
            count++;
            return true;
        }
    }

    return false;  
}


MovingObject* ArrayMovingObject::get(int index) const {
    if (index < 0 || index >= count) return nullptr;
    return arr_mv_objs[index];
}

bool ArrayMovingObject::isFull () const{
    return count == capacity;
}

int ArrayMovingObject::size() const{
    return count;
}

string ArrayMovingObject::str() const {
    string ss;
    ss = "ArrayMovingObject[count=" + to_string(count) 
       + ";capacity=" + to_string(capacity);
    if(count != 0) ss+= ";";

    for (int i = 0; i < count; ++i) {
        if (arr_mv_objs[i]) {
            ss + arr_mv_objs[i]->str(); 
            if (i != count - 1) ss + ";";
        }
    }

    ss += "]";
    return ss;
}

ArrayMovingObject::~ArrayMovingObject() {
    if (arr_mv_objs != nullptr) {
        delete[] arr_mv_objs;
        arr_mv_objs = nullptr;
    }
}

//================Class Configuration================
Configuration::Configuration(const string& filepath)
        : arr_walls(nullptr), arr_fake_walls(nullptr),
          num_walls(0), num_fake_walls(0) {
        map_num_rows = 0;
        map_num_cols = 0;
        max_num_moving_objects = 0;
        sherlock_moving_rule = "";
        sherlock_init_pos = Position();
        sherlock_init_hp = 0;
        sherlock_init_exp = 0;
        watson_moving_rule = "";
        watson_init_pos = Position();
        watson_init_hp = 0;
        watson_init_exp = 0;
        criminal_init_pos = Position();
        num_steps = 0;

        ifstream file(filepath);
        if (!file.is_open()) {
            cerr << "Khong mo duoc file: " << filepath << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.empty()) continue;
            size_t pos_equal = line.find('=');
            if (pos_equal == string::npos) continue;

            string key = line.substr(0, pos_equal);
            string value = line.substr(pos_equal + 1);

            key.erase(remove_if(key.begin(), key.end(), ::isspace), key.end());
            value.erase(remove_if(value.begin(), value.end(), ::isspace), value.end());

            if (key == "MAP_NUM_ROWS") {
                map_num_rows = stoi(value);
            }
            else if (key == "MAP_NUM_COLS") {
                map_num_cols = stoi(value);
            }
            else if (key == "MAX_NUM_MOVING_OBJECTS") {
                max_num_moving_objects = stoi(value);
            }
            else if (key == "ARRAY_WALLS") {
                if (!parsePositionList(value, arr_walls, num_walls)) {
                    cerr << "Loi dinh dang ARRAY_WALLS\n";
                }
            }
            else if (key == "ARRAY_FAKE_WALLS") {
                if (!parsePositionList(value, arr_fake_walls, num_fake_walls)) {
                    cerr << "Loi dinh dang ARRAY_FAKE_WALLS\n";
                }
            }
            else if (key == "SHERLOCK_MOVING_RULE") {
                sherlock_moving_rule = value;
            }
            else if (key == "SHERLOCK_INIT_POS") {
                if (!parsePosition(value, sherlock_init_pos)) {
                    cerr << "Loi dinh dang SHERLOCK_INIT_POS\n";
                }
            }
            else if (key == "SHERLOCK_INIT_HP") {
                sherlock_init_hp = stoi(value);
            }
            else if (key == "SHERLOCK_INIT_EXP") {
                sherlock_init_exp = stoi(value);
            }
            else if (key == "WATSON_MOVING_RULE") {
                watson_moving_rule = value;
            }
            else if (key == "WATSON_INIT_POS") {
                if (!parsePosition(value, watson_init_pos)) {
                    cerr << "Loi dinh dang WATSON_INIT_POS\n";
                }
            }
            else if (key == "WATSON_INIT_HP") {
                watson_init_hp = stoi(value);
            }
            else if (key == "WATSON_INIT_EXP") {
                watson_init_exp = stoi(value);
            }
            else if (key == "CRIMINAL_INIT_POS") {
                if (!parsePosition(value, criminal_init_pos)) {
                    cerr << "Loi dinh dang CRIMINAL_INIT_POS\n";
                }
            }
            else if (key == "NUM_STEPS") {
                num_steps = stoi(value);
            }
        }

        file.close();
}

bool Configuration::parsePosition(const string& s, Position& pos) {
        if (s.size() < 5 || s.front() != '(' || s.back() != ')') return false;
        string content = s.substr(1, s.size() - 2);
        int r, c;
        char comma;
        stringstream ss(content);
        if (!(ss >> r >> comma >> c) || comma != ',') return false;
        pos = Position(r, c);
        return true;

}

bool Configuration::parsePositionList(const string& s, Position*& arr, int& count) {
        if (s.size() < 2 || s.front() != '[' || s.back() != ']') return false;

        string content = s.substr(1, s.size() - 2);
        count = 1;
        for (char ch : content) {
            if (ch == ';') count++;
        }

        arr = new Position[count];
        for (int i = 0; i < count; ++i) {
            arr[i] = Position(0, 0);  
        }

        stringstream ss(content);
        string item;
        int idx = 0;
        while (getline(ss, item, ';')) {
            item.erase(remove_if(item.begin(), item.end(), ::isspace), item.end());
            if (item.size() < 5 || item.front() != '(' || item.back() != ')') {
                delete[] arr;
                arr = nullptr;
                count = 0;
                return false;
            }
            string coord = item.substr(1, item.size() - 2);
            int r, c;
            char comma;
            stringstream sc(coord);
            if (!(sc >> r >> comma >> c) || comma != ',') {
                delete[] arr;
                arr = nullptr;
                count = 0;
                return false;
            }
            arr[idx++] = Position(r, c);
        }
        return true;
    }

string Configuration::str() const {
        stringstream ss;
        ss << "Configuration[\n";
        ss << "MAP_NUM_ROWS=" << map_num_rows << "\n";
        ss << "MAP_NUM_COLS=" << map_num_cols << "\n";
        ss << "MAX_NUM_MOVING_OBJECTS=" << max_num_moving_objects << "\n";

        ss << "NUM_WALLS=" << num_walls << "\n";
        ss << "ARRAY_WALLS=[";
        for (int i = 0; i < num_walls; i++) {
            ss << arr_walls[i].str();
            if (i != num_walls - 1) ss << ";";
        }
        ss << "]\n";

        ss << "NUM_FAKE_WALLS=" << num_fake_walls << "\n";
        ss << "ARRAY_FAKE_WALLS=[";
        for (int i = 0; i < num_fake_walls; i++) {
            ss << arr_fake_walls[i].str();
            if (i != num_fake_walls - 1) ss << ";";
        }
        ss << "]\n";

        ss << "SHERLOCK_MOVING_RULE=" << sherlock_moving_rule << "\n";
        ss << "SHERLOCK_INIT_POS=" << sherlock_init_pos.str() << "\n";
        ss << "SHERLOCK_INIT_HP=" << sherlock_init_hp << "\n";
        ss << "SHERLOCK_INIT_EXP=" << sherlock_init_exp << "\n";

        ss << "WATSON_MOVING_RULE=" << watson_moving_rule << "\n";
        ss << "WATSON_INIT_POS=" << watson_init_pos.str() << "\n";
        ss << "WATSON_INIT_HP=" << watson_init_hp << "\n";
        ss << "WATSON_INIT_EXP=" << watson_init_exp << "\n";

        ss << "CRIMINAL_INIT_POS=" << criminal_init_pos.str() << "\n";
        ss << "NUM_STEPS=" << num_steps << "\n";
        ss << "]";
        return ss.str();
}

Configuration::~Configuration() {
        if (arr_walls) {
            delete[] arr_walls;
            arr_walls = nullptr;
        }
        if (arr_fake_walls) {
            delete[] arr_fake_walls;
            arr_fake_walls = nullptr;
        }
}

//================Class RobotC====================
RobotC::RobotC ( int index , const Position & init_pos , Map * map , Criminal *criminal ) :
Robot(index, init_pos, map, "C"), criminal(criminal), robot_type(RobotType::C){
    item = createItemAtPosition(init_pos);
}

Position RobotC::getNextPosition(){
    
    int robot_r = pos.getRow();
    int robot_c = pos.getCol();
    
    int crim_r = criminal->getPos().getRow();
    int crim_c = criminal->getPos().getRow();
    
    Position bestPos = pos;
    int maxDist = pos.manhattanDistance(criminal->getPos());

    // Tru?ng h?p "U" - Uu ti�n cao nh?t
    Position posU(robot_r - 1, robot_c);
    if (map && map->isValid(posU, this)) {
        int dist = abs(posU.getRow() - crim_r) + abs(posU.getCol() - crim_c);
        if (dist > maxDist || (dist == maxDist && bestPos == pos)) {
            maxDist = dist;
            bestPos = posU;
        }
    }

    // Tru?ng h?p "L"
    Position posL(robot_r, robot_c - 1);
    if (map && map->isValid(posL, this)) {
        int dist = abs(posU.getRow() - crim_r) + abs(posU.getCol() - crim_c);
        if (dist > maxDist || (dist == maxDist && bestPos == pos)) {
            maxDist = dist;
            bestPos = posL;
        }
    }

    // Tru?ng h?p "D"
    Position posD(robot_r + 1, robot_c);
    if (map && map->isValid(posD, this)) {
        int dist = abs(posU.getRow() - crim_r) + abs(posU.getCol() - crim_c);
        if (dist > maxDist || (dist == maxDist && bestPos == pos)) {
            maxDist = dist;
            bestPos = posD;
        }
    }

    // Tru?ng h?p "R" - Uu ti�n th?p nh?t
    Position posR(robot_r, robot_c + 1);
    if (map && map->isValid(posR, this)) {
        int dist = abs(posU.getRow() - crim_r) + abs(posU.getCol() - crim_c);
        if (dist > maxDist || (dist == maxDist && bestPos == pos)) {
            maxDist = dist;
            bestPos = posR;
        }
    }
    
    return bestPos;
}

int RobotC::getDistance(Sherlock* sherlock){
    return pos.manhattanDistance(sherlock->getPos());    
}

int RobotC::getDistance(Watson * watson){
    return pos.manhattanDistance(watson->getPos());    
}

void RobotC::move(){
    if(!(pos == getNextPosition())){
        pos = getNextPosition();
    }
}

string RobotC::str() const {
    string type_str;
    switch (robot_type) {
        case C:  type_str = "C";  break;
        case S:  type_str = "S";  break;
        case W:  type_str = "W";  break;
        case SW: type_str = "SW"; break;
        default: type_str = "Unknown";
    }

    stringstream ss;
    ss << "Robot[pos=" << pos.str()
       << ";type=" << type_str
       << ";dist=" << "" << "]";
    return ss.str();
}

RobotC::~RobotC(){}

//================Class RobotS====================
RobotS::RobotS ( int index , const Position & init_pos , Map * map , Criminal *criminal , Sherlock * sherlock ) :
Robot(index, init_pos, map, "S"), criminal(criminal),sherlock(sherlock), robot_type(RobotType::S){
    item = createItemAtPosition(init_pos);
}
    
Position RobotS::getNextPosition() {
    int robot_r = pos.getRow();
    int robot_c = pos.getCol();

    int sherlock_r = sherlock->getPos().getRow();
    int sherlock_c = sherlock->getPos().getCol();

    Position directions[4] = {
        Position(robot_r - 1, robot_c),     // Up
        Position(robot_r, robot_c + 1),     // Right
        Position(robot_r + 1, robot_c),     // Down
        Position(robot_r, robot_c - 1)      // Left
    };

    Position bestPos = Position::npos;
    int minDist = INT_MAX;

    for (int i = 0; i < 4; ++i) {
        Position candidate = directions[i];

        if (map && map->isValid(candidate, this)) {
            int dist = candidate.manhattanDistance(sherlock->getPos());
            if (dist < minDist) {
                minDist = dist;
                bestPos = candidate;
            }
        }
    }

    return bestPos;
}
    
int RobotS::getDistance() const{
    return pos.manhattanDistance(sherlock->getPos());
}
    
void RobotS::move(){
    if(!(getNextPosition() == Position::npos)){
        pos = getNextPosition();
    }
}
    
string RobotS::str() const{
    string type_str;
    switch (robot_type) {
        case C:  type_str = "C";  break;
        case S:  type_str = "S";  break;
        case W:  type_str = "W";  break;
        case SW: type_str = "SW"; break;
        default: type_str = "Unknown";
    }

    stringstream ss;
    ss << "Robot[pos=" << pos.str()
       << ";type=" << type_str
       << ";dist=" << getDistance() << "]";
    return ss.str();
}

RobotS::~RobotS(){}

//================Class RobotW====================
RobotW::RobotW ( int index , const Position & init_pos , Map * map , Criminal *criminal , Watson * watson ) :
Robot(index, init_pos, map, "W"), criminal(criminal), watson(watson), robot_type(RobotType::W){
    item = createItemAtPosition(init_pos);
}

Position RobotW::getNextPosition() {
    int robot_r = pos.getRow();
    int robot_c = pos.getCol();

    int watson_r = watson->getPos().getRow();
    int watson_c = watson->getPos().getCol();

    Position directions[4] = {
        Position(robot_r - 1, robot_c),     // Up
        Position(robot_r, robot_c + 1),     // Right
        Position(robot_r + 1, robot_c),     // Down
        Position(robot_r, robot_c - 1)      // Left
    };

    Position bestPos = Position::npos;
    int minDist = INT_MAX;

    for (int i = 0; i < 4; ++i) {
        Position candidate = directions[i];

        if (map && map->isValid(candidate, this)) {
            int dist = candidate.manhattanDistance(watson->getPos());
            if (dist < minDist) {
                minDist = dist;
                bestPos = candidate;
            }
        }
    }

    return bestPos;
}

int RobotW::getDistance() const{
    return pos.manhattanDistance(watson->getPos());
}
    
void RobotW::move(){
    if(!(getNextPosition() == Position::npos)){
        pos = getNextPosition();
    }
}
    
string RobotW::str() const{
    string type_str;
    switch (robot_type) {
        case C:  type_str = "C";  break;
        case S:  type_str = "S";  break;
        case W:  type_str = "W";  break;
        case SW: type_str = "SW"; break;
        default: type_str = "Unknown";
    }

    stringstream ss;
    ss << "Robot[pos=" << pos.str()
       << ";type=" << type_str
       << ";dist=" << getDistance() << "]";
    return ss.str();
}

RobotW::~RobotW(){}

//================Class RobotSW====================
RobotSW::RobotSW ( int index , const Position & init_pos , Map * map , Criminal *criminal, Sherlock * sherlock, Watson* watson ) : 
Robot(index, init_pos, map, "SW"), criminal(criminal), sherlock(sherlock), watson(watson), robot_type(RobotType::SW){
    item = createItemAtPosition(init_pos);
}

Position RobotSW::getNextPosition() {
    int robot_r = pos.getRow();
    int robot_c = pos.getCol();

    Position directions[4] = {
        Position(robot_r - 1, robot_c),     // Up
        Position(robot_r, robot_c + 1),     // Right
        Position(robot_r + 1, robot_c),     // Down
        Position(robot_r, robot_c - 1)      // Left
    };

    Position bestPos = Position::npos;
    int minDist = INT_MAX;

    for (int i = 0; i < 4; ++i) {
        Position candidate = directions[i];

        if (map && map->isValid(candidate, this)) {
            int dist = candidate.manhattanDistance(sherlock->getPos()) + candidate.manhattanDistance(watson->getPos());
            if (dist < minDist) {
                minDist = dist;
                bestPos = candidate;
            }
        }
    }
    
    for (int i = 0; i < 4; ++i) {
        Position candidate = directions[i];

        if (map && map->isValid(candidate, this)) {
            int dist = candidate.manhattanDistance(sherlock->getPos()) + candidate.manhattanDistance(watson->getPos());
            if (dist < minDist) {
                minDist = dist;
                bestPos = candidate;
            }
        }
    }

    return bestPos;
}

int RobotSW::getDistance() const{
    return pos.manhattanDistance(sherlock->getPos()) + pos.manhattanDistance(watson->getPos());
}

void RobotSW::move(){
    if(!(getNextPosition() == Position::npos)){
        pos = getNextPosition();
    }
}

string RobotSW::str() const{
    string type_str;
    switch (robot_type) {
        case C:  type_str = "C";  break;
        case S:  type_str = "S";  break;
        case W:  type_str = "W";  break;
        case SW: type_str = "SW"; break;
        default: type_str = "Unknown";
    }

    stringstream ss;
    ss << "Robot[pos=" << pos.str()
       << ";type=" << type_str
       << ";dist=" << getDistance() << "]";
    return ss.str();
}

RobotSW::~RobotSW(){}
//================Class BaseItem====================
BaseItem::BaseItem(string name) : name(name){}
BaseItem::~BaseItem(){};

//================Class MagicBook====================
MagicBook::MagicBook() : BaseItem("MagicBook"){}

bool MagicBook::canUse ( Character * obj , Robot * robot ){
    if(robot || !(obj->getExp() <= 350)) return false;
    return true;
}

void MagicBook::use ( Character * obj , Robot * robot ){
    obj->setExp(ceil(obj->getExp()*1.25));
}

ItemType MagicBook::getType(){
    return MAGIC_BOOK;
}

//================Class EnergyDrink====================
EnergyDrink::EnergyDrink() : BaseItem("EnergyDrink"){}

bool EnergyDrink::canUse ( Character * obj , Robot * robot ){
    if(robot || !(obj->getHp() <= 100)) return false;
    return true;
}

void EnergyDrink::use ( Character * obj , Robot * robot ){
    obj->setHp(ceil(obj->getHp()*1.2));
}

ItemType EnergyDrink::getType(){
    return ENERGY_DRINK;
}

//================Class FirstAid====================
FirstAid::FirstAid() : BaseItem("FirstAid"){}

bool FirstAid::canUse ( Character * obj , Robot * robot ){
    if(robot || !(obj->getHp() <= 100 || obj->getExp() <= 350)) return false;
    return true;
}

void FirstAid::use ( Character * obj , Robot * robot ){
    obj->setHp(ceil(obj->getHp()*1.5));
}

ItemType FirstAid::getType(){
    return FIRST_AID;
}
//================Class ExcemptionCard====================
ExcemptionCard::ExcemptionCard() : BaseItem("ExcemptionCard"){}

bool ExcemptionCard::canUse ( Character * obj , Robot * robot ){
    if(robot && obj->getName() == "sherlock" && obj->getHp() % 2 == 1) return true;
    return false;
}

void ExcemptionCard::use ( Character * obj , Robot * robot ){
}

ItemType ExcemptionCard::getType(){
    return EXCEMPTION_CARD;
}

//================Class PassingCard====================
PassingCard::PassingCard(string challenge) : BaseItem("PassingCard"), challenge(challenge){}

bool PassingCard::canUse ( Character * obj , Robot * robot ){
    if(robot && obj->getName() == "watson" && obj->getHp() % 2 == 0) return true;
    return false;
}

void PassingCard::use ( Character * obj , Robot * robot ){
    if (!obj || !robot) return;

    std::string robotType = robot->getName();

    if (challenge == "all" || challenge == robotType) {
        // mi?n th? th�ch th�nh c�ng
        return;
    } else {
        // v?n mi?n nhung b? tr? EXP
        obj->setExp(obj->getExp() - 50);
    }
}

ItemType PassingCard::getType(){
    return PASSING_CARD;
}
//================Class BaseItem====================
BaseItem* createItemAtPosition(const Position& pos) {
    int i = pos.getRow();
    int j = pos.getCol();
    int p = i * j;

    // T�nh s? ch? d?o s
    int s = p;
    while (s >= 10) {
        int sum = 0;
        while (s > 0) {
            sum += s % 10;
            s /= 10;
        }
        s = sum;
    }

    if (s <= 1) return new MagicBook();
    if (s <= 3) return new EnergyDrink();
    if (s <= 5) return new FirstAid();
    if (s <= 7) return new ExcemptionCard();

    // s ? [8, 9] => PassingCard
    int t = (i * 11 + j) % 4;
    std::string challenge;
    switch (t) {
        case 0: challenge = "RobotS"; break;
        case 1: challenge = "RobotC"; break;
        case 2: challenge = "RobotSW"; break;
        case 3: challenge = "all"; break;
    }
    return new PassingCard(challenge);
}

//================Class BaseBag====================
BaseBag::BaseBag(Character* obj, int capacity) : obj(obj), head(nullptr), size(0), capacity(capacity) {}

BaseBag::~BaseBag() {
        Node* cur = head;
        while (cur) {
            Node* next = cur->next;
            delete cur->item;
            delete cur;
            cur = next;
        }
    }

bool BaseBag::insert(BaseItem* item) {
        if (size >= capacity) return false;
        head = new Node(item, head);
        size++;
        return true;
    }

BaseItem* BaseBag::get() { // N?u t�m th?y th� insert v�o t�i c?a ngu?i c�n l?i th�ng qua g?i nhi?u l?nh get d?n khi tr? v? NULL
    if (!obj) return nullptr;


    std::string targetItemName;

    if (obj->getName() == "Sherlock") {
        targetItemName = "PassingCard";
    } else if (obj->getName() == "Watson") {
        targetItemName = "ExemptionCard";
    } else {
        return nullptr;  // Kh�ng ph?i Sherlock hay Watson
    }

    // Duy?t t? d?u d?n cu?i d? t�m th? d?u ti�n ph� h?p
    Node* prev = nullptr;
    Node* cur = head;

    while (cur) {
        if (cur->item->name == targetItemName) {
            // X�a node kh?i danh s�ch li�n k?t
            if (prev) {
                prev->next = cur->next;
            } else {
                head = cur->next;
            }

            BaseItem* result = cur->item;
            delete cur;
            size--;
            return result;
        }
        prev = cur;
        cur = cur->next;
    }
    
    return nullptr;
}

BaseItem* BaseBag::get(ItemType itemType) {
    Node* current = head;
    Node* previous = nullptr;
    while (current != nullptr) {
        if (current->item->getType() == itemType) {
            if (previous != nullptr) {
                BaseItem* temp = head->item;
                head->item = current->item;
                current->item = temp;
            }

            // Xóa Node head
            BaseItem* itemToReturn = head->item;
            Node* tempNode = head; 
            head = head->next;
            delete tempNode;   
            size--;
            return itemToReturn;
        }
        previous = current;
        current = current->next;
    }
    return nullptr;
}

bool BaseBag::checkItem(ItemType item){
    Node* current = head;
    while(current != nullptr){
        if(current->item->getType() == item){
            return true;
        }
        current = current->next;
    }
    return false;
}

string BaseBag::str() const {
    stringstream ss;
    ss << "Bag[count=";

    int count = 0;
    Node* curr = head; 
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }

    ss << count << ";";

    curr = head;
    while (curr != nullptr) {
        ss << curr->item->name; 
        if (curr->next != nullptr) ss << ";";
        curr = curr->next;
    }

    ss << "]";
    return ss.str();
}
//================Class SherlockBag====================
SherlockBag::SherlockBag(Sherlock * sherlock) : BaseBag(sherlock, 13){}

SherlockBag::~SherlockBag() {}

BaseItem* SherlockBag::get() {
    return BaseBag::get();
}

BaseItem* SherlockBag::get(ItemType itemType) {
    return BaseBag::get(itemType);
}

bool SherlockBag::insert(BaseItem* item) {
    return BaseBag::insert(item);
}

string SherlockBag::str() const {
    return BaseBag::str(); 
}

//================Class WatsonBag====================

WatsonBag::WatsonBag(Watson * watson) : BaseBag(watson, 15){}

WatsonBag::~WatsonBag(){}

BaseItem* WatsonBag::get() {
    return BaseBag::get();
}

BaseItem* WatsonBag::get(ItemType itemType) {
    return BaseBag::get(itemType);
}

bool WatsonBag::insert(BaseItem* item) {
    return BaseBag::insert(item);
}

string WatsonBag::str() const {
    return BaseBag::str();
}

//================class StudyPinkProgram====================
bool StudyPinkProgram::isStop() const{
    if (sherlock->getCurrentPosition() == criminal->getCurrentPosition()) return true;
    if (watson->getCurrentPosition() == criminal->getCurrentPosition()) return true;
    if (sherlock->getHp() <= 1 || watson->getHp() <= 1){
        if(sherlock->getHp() <= 1) cout<<"Sherlock dead!"<<endl;
        if(watson->getHp() <= 1) cout<<"Watson dead!"<<endl;
        return true;
    }
    return false;
}

StudyPinkProgram::StudyPinkProgram(const string& config_file_path) {
    // 1. Kh?i t?o d?i tu?ng config t? file
    config = new Configuration(config_file_path);

    // 2. T?o map d?a v�o th�ng tin t? config
    map = new Map(
        config->map_num_rows,
        config->map_num_cols,
        config->num_walls,
        config->arr_walls,
        config->num_fake_walls,
        config->arr_fake_walls
    );
    

    sherlock = new Sherlock(
        0,  // index
        config->sherlock_moving_rule,
        config->sherlock_init_pos,
        map,
        config->sherlock_init_hp,
        config->sherlock_init_exp
    );
    // 5. Kh?i t?o Watson (index = 1)
    watson = new Watson(
        1,  // index
        config->watson_moving_rule,
        config->watson_init_pos,
        map,
        config->watson_init_hp,
        config->watson_init_exp
    );
    // 3. T?o criminal v?i v? tr� kh?i t?o t? config
    criminal = new Criminal(2, config->criminal_init_pos, map, sherlock, watson);
    
    // 6. Kh?i t?o danh s�ch c�c MovingObject
    arr_mv_objs = new ArrayMovingObject(config->max_num_moving_objects);

    // 7. Th�m v�o l?n lu?t: Criminal ? Sherlock ? Watson
    arr_mv_objs->add(criminal);
    arr_mv_objs->add(sherlock);
    arr_mv_objs->add(watson);
}

StudyPinkProgram::~StudyPinkProgram() {
    delete config;
    delete sherlock; 
    delete watson; 
    delete criminal;  
    delete map;
    delete arr_mv_objs;
}
