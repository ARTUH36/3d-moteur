#include <iostream>
#include <cmath>
#include <chrono>
#include <thread>
#include <vector>
#include <windows.h>
#include <sstream>
// #include <print>
#include <atomic>
// #pragma comment(lib, "winmm.lib")
using namespace std;
#include <fstream>
#include <mutex> 


std::mutex engine_mutex; 


vector<vector<float>> cam_coords = {{0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}};
atomic<int> delta_time = 1;
int SCREEN_SIZE_X = 135;
int SCREEN_SIZE_Y = 40;
int cam_pos_z = 0;
int cam_pos_x = 0;
int cam_pos_y = 0;
bool mouse_toggle = false;
atomic<int> lastmouseposx = 106;
atomic<int> lastmouseposy = 26;
atomic<int> gamemode = 1;

atomic<bool> STOP = false;
string buffer;
atomic<int> pitch = 0;
atomic<int> yaw = 0;

void _sleep_(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}
int simulating = 1;
vector<vector<vector<int>>> matrix (
    15, vector<vector<int>>(
        15, vector<int>(
            15, 0
        )
    )
);
const std::string RED = "\033[31m";
const std::string GREEN = "\033[32m";
const std::string BLACK = "\033[30m";
const std::string RESET = "\033[0m";
const std::string YELLOW = "\033[33m";

vector<vector<int>> display (
    SCREEN_SIZE_Y, vector<int>(
        SCREEN_SIZE_X, 0
    )
);

class point {
    public:
    vector<float> coords = {0, 0, 0};
    vector<float> last_dcoords;
    vector<float> dcoords;
    vector<point> connections;
    point* ptr;
    int edind = -1;
    int custom_x = -1;
    int custom_y = -1;
    int custom_index = -1;
    char type;
    int tag = 0;
};
vector<vector<point*>> ref_matrix (
    SCREEN_SIZE_Y, vector<point*> (
        SCREEN_SIZE_X, nullptr
    )
);
float r_angle = 0;
vector<vector<point>> objects = {};
vector<point> lines = {};
void update() {
    // <<---- ТУТ ПОМЕР ПУТІН 
   

    float& zy = cam_coords[0][0];
    float& zx = cam_coords[0][1];
    float& zz = cam_coords[0][2]; //forward
    zx = sin(yaw * 3.14159 / 180) * cos(pitch * 3.14159 / 180); 
    zy = sin(pitch * 3.14159 / 180);
    zz = cos(yaw * 3.14159 / 180) * cos(pitch * 3.14159 / 180);

    float& xy = cam_coords[1][0];
    float& xx = cam_coords[1][1];
    float& xz = cam_coords[1][2]; //right


    xx = -cos(yaw * 3.14159 / 180);
    xy = 0.0f;
    xz = sin(yaw * 3.14159 / 180);

    float& yy = cam_coords[2][0];
    float& yx = cam_coords[2][1];
    float& yz = cam_coords[2][2]; //up

    yy = cos(pitch * 3.14159 / 180);
    yx = -sin(yaw * 3.14159 / 180) * sin(pitch * 3.14159 / 180);
    yz = -cos(yaw * 3.14159 / 180) * sin(pitch * 3.14159 / 180);
    ////////----------===========------------////////


}
void return_cursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleCursorPosition(hOut, {0, 0});
}
void set_cursor(COORD input) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleCursorPosition(hOut, input);
}
vector<vector<int>> pivot_buffer (
    SCREEN_SIZE_Y, vector<int> (
        SCREEN_SIZE_X, -1
    )
); 
void rotate(vector<point>& ac, int vector, int ang) {
    float alpha = 3.14159 * r_angle / 180;
    int index1 = 1;
    int index2 = 2;
  if (vector == 1) {index1 = 1, index2 = 2;}
  if (vector == 2) {index1 = 0, index2 = 2;}
  if (vector == 3) {index1 = 1, index2 = 0;}
    for (point& p : ac) {
        if (p.tag == 3) {continue;}
        float& static_x = p.coords[index1];
        float& static_z = p.coords[index2];

        float x = static_x;
        float z = static_z;

        float modified_z = sin(alpha) * (x - ac[0].coords[1]) + cos(alpha) * (z - ac[0].coords[2]);
        float modified_x = cos(alpha) * (x - ac[0].coords[1]) - sin(alpha) * (z - ac[0].coords[2]);
        
        static_x = modified_x + ac[0].coords[1];
        static_z = modified_z + ac[0].coords[2];
    }
}
void convert(point& p, int ind5) {

    
    vector<float>& cam_z = cam_coords[0];
    vector<float>& cam_x = cam_coords[1];
    vector<float>& cam_y = cam_coords[2];
    
    float& x = p.coords[1];
    float& y = p.coords[0];
    float& z = p.coords[2];

   


    float new_x = cam_x[1] * (x - cam_pos_x) + cam_x[0] * (y - cam_pos_y) + cam_x[2] * (z - cam_pos_z);
    float new_y = cam_y[1] * (x - cam_pos_x) + cam_y[0] * (y - cam_pos_y) + cam_y[2] * (z - cam_pos_z);
    float new_z = cam_z[1] * (x - cam_pos_x) + cam_z[0] * (y - cam_pos_y) + cam_z[2] * (z - cam_pos_z); // DOT PRODUCT

// cout << "----======DEBUG======----" << "\n"
// << zx << "              " << "\n" << zy << "              " << "\n" << 
//  zz << "              " << "\n" << xx << "              " << "\n" << 
//  xy << "              " << "\n" << xz << "              " << "\n" << 
//  yx << "              " << "\n" << yy << "              " << "\n" << 
//  yz << "              " <<"\n"  << "\n" << "yaw: " << yaw << "\n" << "pitch: " << pitch << "              ";
    

//     cout << "----======DEBUG======----" << "\n"
// << cam_z[0]*cam_y[0] +
// cam_z[1]*cam_y[1] +
// cam_z[2]*cam_y[2] << "              " << "\n" << cam_x[0]*cam_z[0] +
// cam_x[1]*cam_z[1] +
// cam_x[2]*cam_z[2] << "\n" << "yaw: " << yaw << "\n" << "pitch: " << pitch << "              ";
// return_cursor();
// cout << "----======DEBUG======----" << "\n"
// << "cam_y: "<< cam_y[0] << " || "
// << cam_y[1] << " || "
// << cam_y[2] << " || " << "\n" <<
// "cam_x: "<< cam_x[0] << " || "
// << cam_x[1] << " || "
// << cam_x[2] << " || " << "\n" <<
// "cam_z: "<< cam_z[0] << " || "
// << cam_z[1] << " || "
// << cam_z[2] << " >>>> ";
// return_cursor();
return_cursor();
    if (new_z > 0.01) {
    float xt = round((new_x * 10 / new_z) + (SCREEN_SIZE_X / 2));
    float yt = round((new_y * 10 / new_z) + (SCREEN_SIZE_Y / 2));

    p.dcoords = {yt, xt};
    p.last_dcoords = {yt, xt};
    if (p.tag == 0) {
    p.tag = 1;
    } 
 

    if (yt < SCREEN_SIZE_Y && xt < SCREEN_SIZE_X && xt > 1 && yt > 1) {
    if (p.tag != 3) {
    display[yt][xt] = 4;
    ref_matrix[yt][xt] = &p; 
    } else {display[yt][xt] = 2; pivot_buffer[yt][xt] = ind5; p.edind = ind5;}
    }
} else {
if (p.tag != 3) {p.tag = 0;}

 p.dcoords = {0, 0};
}
}
void render_lines(point& p) {
    // if (p.dcoords.size() < 2) return; 
    int y = round(p.coords[0]);
    int x = round(p.coords[1]);

    int yt = y;
    int xt = x;
    if (yt < SCREEN_SIZE_Y && xt < SCREEN_SIZE_X && xt > 1 && yt > 1) {
    display[yt][xt] = 1;
    }
}
void render() {
    buffer = "";
    for (vector<int>& i : display) {
        for (int& j : i) {
            if (j == 0) {
                // buffer += BLACK;
                buffer += " ";
                // buffer += RESET;
            }
            if (j == 1) {
                buffer += GREEN;
                buffer += '1';
                buffer += RESET;
            }
            if (j == 2) {
                buffer += RED;
                buffer += '2';
                buffer += RESET;
            }
            if (j == 4) {
                buffer += YELLOW;
                buffer += '4';
                buffer += RESET;
            }
        }
        buffer+="\n";
    }
    std::cout << buffer;

    return_cursor();
    
}
void clear() {
    for (vector<int>& i : display) {
        for (int& j : i) {
            j = 0;
        }
    }
    for (vector<int>& j : pivot_buffer) {
        for (int& t : j) {
            t = -1;
        }
    }
    for (vector<point*>& j : ref_matrix) {
        for (point*& t : j) {
            t = nullptr;
        }
    }
}

void center() {

    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    SetCursorPos(screenWidth / 2, screenHeight / 2);
}
int lastmovex = 2;
int lastmovey = 2;
vector<vector<vector<int>>> debug1;
vector<vector<point>> VM1;
bool mouse_movement = true;
vector<vector<int>> cube_edges = {
    {1, 2}, {2, 3}, {3, 4}, {4, 1},
    
    
    {5, 6}, {6, 7}, {7, 8}, {8, 5},
    
    
    {1, 5}, {2, 6}, {3, 7}, {4, 8}
    };
vector<vector<vector<int>>> edges = {cube_edges};
vector<point> buffer4 = {};
COORD firstclick = {-1, -1};
COORD secondclick = {-1, -1};
int draw_mode = 1;
float t = 0;
COORD start_pos = {-1, -1};
int state = 0;
int complete4;
atomic<int> filled = 0;
vector<vector<int>> buffer5 = {}; 
bool filled2 = false;
bool edit_mode = false;
void resize(int x, int y, int z, vector<point>& ac, point& b) {
    // vector<point> xc;
    // vector<point> yc;
    // vector<point> zc;

    // int c_yaw = yaw % 360;

if (!edit_mode) {
    for (point& i : ac) {
      
        if ((i.coords[0] == b.coords[0])) {
            i.coords[0] += y * cam_coords[2][0];
            
            // i.coords[1] += x * cam_coords[1][1];
        }
        if ((i.coords[1] == b.coords[1])) {
            i.coords[1] += x * cam_coords[1][1];
            i.coords[1] += y * cam_coords[2][1];
            
        }
        if ((i.coords[2] == b.coords[2])) {
            i.coords[2] += x * cam_coords[1][2];
            i.coords[2] += y * cam_coords[2][2];
            // i.coords[2] += y * cam_coords[2][2];
            
        }
        if (i.tag == 3) {
            i.coords[0] += y / 2;
            i.coords[1] -= x / 2;
        }
    } 
    } else {
        for (point& i : ac) {

        float dt_y = cam_coords[0][0] * i.coords[0];
        float dt_x = cam_coords[0][1] * i.coords[1];
        float dt_z = cam_coords[0][2] * i.coords[2];


      
        if ((i.coords[0] == b.coords[0]) && (i.coords[1] == b.coords[1])) {
            i.coords[0] += y * cam_coords[2][0] * cam_coords[0][2];
            i.coords[1] += x * cam_coords[1][1] * cam_coords[0][2];
            
            // i.coords[1] += x * cam_coords[1][1];
        }
        if ((i.coords[1] == b.coords[1]) && (i.coords[2] == b.coords[2])) {
            i.coords[1] += x * cam_coords[1][1]  * cam_coords[0][0];
            i.coords[2] += y * cam_coords[2][2]  * cam_coords[0][0];
            
        }
        if ((i.coords[2] == b.coords[2]) && (i.coords[0] == b.coords[0])) {
            i.coords[2] += x * cam_coords[1][2] * cam_coords[0][1];
            i.coords[0] += y * cam_coords[2][0] * cam_coords[0][1];
            // i.coords[2] += y * cam_coords[2][2];
            
        }
        if (i.tag == 3) {
            i.coords[0] += y / 2;
            i.coords[1] -= x / 2;
        }
    } 
    }


}
int rot = 1;  
void rotate_object(int c_angle, vector<point>& ac) {
    const point& pivot = *ac[7].ptr;
    for (point& i : ac) {
        if (i.tag == 3) { continue;
        }
        int static_y = i.coords[0];
        int static_x = i.coords[1];
        i.coords[0] = (sin(c_angle * 3.14159 / 180) * (static_x - pivot.coords[1])) + (cos(c_angle * 3.14159 / 180) * (static_y - pivot.coords[0])) ;
        i.coords[1] = (cos(c_angle * 3.14159 / 180) * (static_x - pivot.coords[1])) - (sin(c_angle * 3.14159 / 180) * (static_y - pivot.coords[0])) ;

        i.coords[0] += pivot.coords[0];
        i.coords[1] += pivot.coords[1];


    }
}
int ang = 0;
bool complete6 = false;
void mouse_move(vector<point>& cube) {
    
    HANDLE Mouse_handle = GetStdHandle(STD_INPUT_HANDLE);

    if (Mouse_handle != INVALID_HANDLE_VALUE) {
        DWORD prevmode;
        GetConsoleMode(Mouse_handle, &prevmode);
        DWORD newmode = prevmode | ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS;
        newmode &= ~ENABLE_QUICK_EDIT_MODE;
        SetConsoleMode(Mouse_handle, newmode);

        INPUT_RECORD irInBuf[128];
        DWORD cNumread;
    while (simulating == 1) {
        if (!STOP) {

    
        
        DWORD numEvents = 0;


        GetNumberOfConsoleInputEvents(Mouse_handle, &numEvents);

    if (numEvents > 0) {
        
            if (ReadConsoleInput(Mouse_handle, irInBuf, 128, &cNumread)) {
                for (int i = 0; i < cNumread; i++) {
                    if (irInBuf[i].EventType == MOUSE_EVENT) {
                        MOUSE_EVENT_RECORD mer = irInBuf[i].Event.MouseEvent;
                        if (gamemode == 1 && mouse_toggle) {
                        if (mer.dwEventFlags == MOUSE_MOVED) {
                            
                            if (!mouse_movement) {
                                lastmouseposx = mer.dwMousePosition.X; 
                                lastmouseposy = mer.dwMousePosition.Y;
                                // lastmouseposx = 106;
                                // lastmouseposy = 26;
                                mouse_movement = true;
                                continue;
                            }

                            
                            int move_x = lastmouseposx - mer.dwMousePosition.X;
                            int move_y = lastmouseposy - mer.dwMousePosition.Y;

                            
                            pitch-=move_y * 3;
                            yaw+=move_x * 2;
                            lastmouseposx = mer.dwMousePosition.X;
                            lastmouseposy = mer.dwMousePosition.Y;

                            lastmovex = move_x;
                            lastmovey = move_y;
                            
                            mouse_movement = false;

                            center();
                            
                        }}
                        if (mer.dwEventFlags == 0) {
                            if (mer.dwButtonState == FROM_LEFT_1ST_BUTTON_PRESSED) {
                                if (pivot_buffer[mer.dwMousePosition.Y][mer.dwMousePosition.X] != -1) {
                                state = 1;
                                    if (start_pos.X == -1 && start_pos.Y == -1) {
                                    
                                    start_pos.X = mer.dwMousePosition.X;
                                    start_pos.Y = mer.dwMousePosition.Y;
                                }
                            
                                      
                                
                                complete4 = 1;}
                                if (ref_matrix[mer.dwMousePosition.Y][mer.dwMousePosition.X] != nullptr) {
                                    if ((start_pos.X == -1) && (start_pos.Y == -1)) {
                                    start_pos.X = mer.dwMousePosition.X;
                                    start_pos.Y = mer.dwMousePosition.Y;
                                    }
                                    complete4 = 1;
                                }

                                _sleep_(50);
                            } else {
                                if ((complete4 == 1) && (pivot_buffer[start_pos.Y][start_pos.X] != -1)) {
                                int ind6 = pivot_buffer[start_pos.Y][start_pos.X];
                                state = start_pos.X ;
                                int diff1 = start_pos.X - mer.dwMousePosition.X;
                                objects[ind6][0].coords[1] -= diff1 * cam_coords[1][1];
                                objects[ind6][0].coords[2] -= diff1 * cam_coords[1][2];
                                
                                int diff2 = start_pos.Y - mer.dwMousePosition.Y;
                                start_pos = {-1, -1};
                                objects[ind6][0].coords[0] -= diff2 * cam_coords[2][0];
                                objects[ind6][0].coords[2] -= diff2 * cam_coords[2][2];
                                complete4 = 0;

                                for (point& b : objects[ind6]) {
                                    if (b.tag != 3) {
                                    b.coords[1] -= diff1 * cam_coords[1][1];
                                    b.coords[2] -= diff1 * cam_coords[1][2];
                                    b.coords[2] -= diff2 * cam_coords[2][2];
                                    b.coords[0] -= diff2 * cam_coords[2][0];
                                    }
                                }
                                
                                }
                                if ((complete4 == 1) && (ref_matrix[start_pos.Y][start_pos.X] != nullptr)) {
                                    complete4 = 0;

                                    int diffx = mer.dwMousePosition.X - start_pos.X;
                                    int diffy = mer.dwMousePosition.Y - start_pos.Y;
                                    point j = *ref_matrix[start_pos.Y][start_pos.X];
                                    
                                    resize(diffx, diffy, 0, objects[j.edind], j);
                                    j.coords[0] += diffy;
                                    j.coords[1] -= diffx;

                                    start_pos.X = -1;
                                    start_pos.Y = -1;

                                } 
                                if (mer.dwButtonState == RIGHTMOST_BUTTON_PRESSED) {
                                    
                                    if (pivot_buffer[mer.dwMousePosition.Y][mer.dwMousePosition.X] != -1) {
                                        int ind4 = pivot_buffer[mer.dwMousePosition.Y][mer.dwMousePosition.X];
                                        // std::lock_guard<std::mutex> lock(engine_mutex);
                                        if (!filled2) {
                                        objects.push_back({});
                                        // point j = pivot4;
                                        vector<vector<int>> edges1 = edges[ind4];

                                        edges.push_back(edges1);
                                        filled2 = true;
                                    }
                                        for (point& i : objects[ind4]) {
                                            point j;
                                            j = i;
                                            j.coords[0]-=5;
                                            j.edind = edges.size() - 1;
                                            objects.back().push_back(j);
                                            
                                            
                                        }
                                        filled2 = false;
                                    }
                                    _sleep_(100);
                                }
                                if (mer.dwButtonState == FROM_LEFT_2ND_BUTTON_PRESSED) {
                                    if (pivot_buffer[mer.dwMousePosition.Y][mer.dwMousePosition.X] != -1) {
                                        int ind7 = pivot_buffer[mer.dwMousePosition.Y][mer.dwMousePosition.X];
                                        

                                        rotate(objects[ind7], rot, 20);
                                        _sleep_(50);
                                    }
                                }
                                
                            }   
                                          }
                            if (mer.dwEventFlags == MOUSE_WHEELED) {
                                    
                                    if ((short)HIWORD(mer.dwButtonState) > 0) {
                                        r_angle += 22.5;
                                    } else {
                                        r_angle -= 22.5;
                                    }
                                    _sleep_(60);
                                }   
                    
                    if (gamemode == 2) {
                        if (filled == 0) {
                        edges.push_back(buffer5);
            vector<point> object1;
            objects.push_back(object1);
            point PIVOT2;
            PIVOT2.tag = 3;
            objects.back().push_back(PIVOT2);
            filled = 1;
                        }
                        
                        if (mer.dwEventFlags == 0) {
                            if (mer.dwButtonState == FROM_LEFT_1ST_BUTTON_PRESSED) {
        int x = mer.dwMousePosition.X;
        int y = mer.dwMousePosition.Y;


        display[y][x] = 2;
        point new_point1;
        point new_point2;

        new_point1.custom_index = (int)objects.back().size();
        new_point2.custom_index = (int)objects.back().size() + 1;

        
        vector<int> edges1 = {new_point1.custom_index, new_point2.custom_index};

        edges[edges.size() - 1].push_back(edges1);
        new_point1.custom_x = x;
        new_point1.custom_y = y;
        new_point2.custom_x = x;
        new_point2.custom_y = y;
        
        int upper = 10;
        int down = 4;

        vector<float> coords1 = {(float)y, (float)upper, (float)x};
        float small_buffer = coords1[draw_mode];
        if (draw_mode != upper) {
            coords1[draw_mode] = (float)upper;
            coords1[1] = small_buffer;
        }
        vector<float> coords2 = {(float)y, (float)down, (float)x};
        small_buffer = coords2[draw_mode];
        if (draw_mode != down) {
            coords2[draw_mode] = (float)down;
            coords2[1] = small_buffer;
        }
        new_point1.coords = coords1;
        new_point2.coords = coords2;
        
        objects.back()[0].coords = coords1;
        

        objects[objects.size() - 1].push_back(new_point1);
        objects[objects.size() - 1].push_back(new_point2);

        buffer4.push_back(new_point1);
        buffer4.push_back(new_point2);
        
        
        // edges.push_back({});

        }
    if (mer.dwButtonState == RIGHTMOST_BUTTON_PRESSED) {
        int x = mer.dwMousePosition.X;
        int y = mer.dwMousePosition.Y;

        if (firstclick.X == -1 && firstclick.Y == -1) {
        firstclick = {(short)x, (short)y};
        // vector<vector<int>> edges1 = {};
        // edges.push_back(edges1);
        } else {
            if (secondclick.X != -1 && secondclick.Y != -1) {
            firstclick = secondclick;
            }
            secondclick = {(short)x, (short)y};
        }
        if (secondclick.X != -1 && secondclick.Y != -1) {
        for (const point& i : buffer4) {
            if (firstclick.X == i.custom_x && firstclick.Y == i.custom_y) {
                for (const point& j : buffer4) {
                    if (i.custom_index == j.custom_index) {continue;}
                    if (j.custom_x == secondclick.X && j.custom_y == secondclick.Y) {
                        
                        vector<int> tm1 = {i.custom_index, j.custom_index};
                        vector<vector<int>>& edges1 = edges[edges.size() - 1];
                        edges1.push_back(tm1);


                    }
                }
            }
        }
    }
    }
                        }
                        
                    }
                }
            }
            
        }
        
    }} else {_sleep_(200);}  } 
    _sleep_(10);}
}
void save_map() {
    std::ofstream myfile("map1.sim");

    if (!(myfile.is_open())) {
        return;
    }

    myfile << objects.size() << " " << edges.size() << "\n";



    for (vector<point>& ac : objects) {
        myfile << ac.size() << "\n";
        for (point& i : ac) {
            myfile << i.tag << "\n";
            myfile << i.coords[0] << "  " << i.coords[1] << "  " << i.coords[2] << "  " << "\n";
            
            myfile << i.edind << "\n";
        }

    }

    for (vector<vector<int>>& j : edges) {
        myfile << j.size() << "\n";
        for (vector<int>& t : j) {
            myfile << t[0] << "  " <<  t[1] << "\n";
        }
        myfile << " \n ";
    }

    myfile.close();

}
void load_map() {
    objects.clear();
    edges.clear();
    std::ifstream myfile("map1.sim");

    if (!(myfile.is_open())) {
        return;
    }

    int obj_size;
    int edg_size;
    myfile >> obj_size;
    
    myfile >> edg_size;

    for (int i = 0; i < obj_size; i++) {
        int insize;
        vector<point> ac_temp = {};
        myfile >> insize;
        for (int j = 0; j < insize; j++) {
            point p;
            myfile >> p.tag;
            myfile >> p.coords[0] >> p.coords[1] >> p.coords[2];

            myfile >> p.edind;
            ac_temp.push_back(p);
        }
        objects.push_back(ac_temp);
        
    }
    for (int i = 0; i < edg_size; i++) {
        int insize;
        vector<vector<int>> edg_temp = {};
        myfile >> insize;
        for (int j = 0; j < insize; j++) {
            int fp; 
            int sp;
            myfile >> fp >> sp; 

            edg_temp.push_back({fp, sp});
        }
        edges.push_back(edg_temp);
    }


    myfile.close();

    STOP = false;
}

vector<vector<point>> VM2 = {};
void import_obj() {
    objects.clear();
    edges.clear();
    std::ifstream obj2sim("test2.obj");
    std::string l;
    vector<point> blend = {};
    vector<vector<int>> edgblend = {};
    int cind = -1;
    int ind8 = objects.size();
    
    while (std::getline(obj2sim, l)) {
        std::stringstream ss(l);

        if (((l[0] != 'v') && (l[0] != 'f')) || (l.empty())) {
            continue;
        }
        char b;
        ss >> b;

        if (b == 'v') {
        cind++;
        float x, y, z;
        ss >> x >> y >> z;
        point point_blend;
        point_blend.coords = {y, x, z};
        point_blend.edind = ind8;
        point_blend.custom_index = cind;
        blend.push_back(point_blend);
        }

        if (b == 'f') {
            int v1, v2, v3;

            ss >> v1 >> v2 >> v3;
            v1 -= 1;
            v2 -= 1;
            v3 -= 1;

            edgblend.push_back({v1, v2});
            edgblend.push_back({v2, v3});
            edgblend.push_back({v3, v1});
        }


    }
    obj2sim.close();
    objects.push_back(blend);
    edges.push_back(edgblend);

    STOP = false;
}
 
void listener() {
    int speed = 2 * delta_time; 
    while (simulating == 1) {
      if (gamemode == 1) {
        if (GetAsyncKeyState('S') & 0x8000) {
            if (!(GetAsyncKeyState(VK_CONTROL) & 0x8000)) { 
            cam_pos_x -= cam_coords[0][1] * speed; 
            cam_pos_y -= cam_coords[0][0] * speed;
            cam_pos_z -= cam_coords[0][2] * speed;
            } else {
                save_map();
            }
            _sleep_(140);
            
        }
        if (GetAsyncKeyState('W') & 0x8000) {
            cam_pos_x += cam_coords[0][1] * speed; 
            cam_pos_y += cam_coords[0][0] * speed;
            cam_pos_z += cam_coords[0][2] * speed;
            _sleep_(140);
            
        }
        if (GetAsyncKeyState('A') & 0x8000) {
            cam_pos_x -= cam_coords[1][1] * speed; 
            cam_pos_y -= cam_coords[1][0] * speed;
            cam_pos_z -= cam_coords[1][2] * speed;
            _sleep_(140);
            
        }
        if (GetAsyncKeyState('L') & 0x8000) {
            lastmouseposx = 106;
            lastmouseposy = 26;
            mouse_toggle = !mouse_toggle;
            
            _sleep_(140);
            
        }
        if (GetAsyncKeyState('D') & 0x8000) {
            cam_pos_x += cam_coords[1][1] * speed; 
            cam_pos_y += cam_coords[1][0] * speed;
            cam_pos_z += cam_coords[1][2] * speed;
            _sleep_(140);
            
        }
        if (GetAsyncKeyState('R') & 0x8000) {
            edit_mode = !edit_mode;
            _sleep_(100);
            
        }
        
        if (GetAsyncKeyState(VK_UP) & 0x8000) {
            pitch-=5;
            update();
            _sleep_(140);


        }
        if (GetAsyncKeyState(VK_DOWN) & 0x8000) {
            pitch+=5;
            update();
            _sleep_(140);


        }
        if (GetAsyncKeyState(VK_LEFT) & 0x8000) {
            yaw+=5;
            update();
            _sleep_(140);


        }
        if (GetAsyncKeyState('1') & 0x8000) {
            rot = 1;
            _sleep_(140);


        }
        if (GetAsyncKeyState('2') & 0x8000) {
            rot = 2;
            _sleep_(140);


        }
        if (GetAsyncKeyState('3') & 0x8000) {
            rot = 3;
            _sleep_(140);


        }
        if (GetAsyncKeyState(VK_RIGHT) & 0x8000) {
            yaw-=5;
            update();
            _sleep_(140);

        }
        if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
            cam_pos_x -= cam_coords[2][1] * speed; 
            cam_pos_y -= cam_coords[2][0] * speed;
            cam_pos_z -= cam_coords[2][2] * speed;
            _sleep_(140);
        }
        if (GetAsyncKeyState(VK_SHIFT) & 0x8000) {
            cam_pos_x += cam_coords[2][1] * speed; 
            cam_pos_y += cam_coords[2][0] * speed;
            cam_pos_z += cam_coords[2][2] * speed;
            _sleep_(140);

        }
        if ((GetAsyncKeyState(VK_CONTROL) & 0x8000) && (GetAsyncKeyState('O') & 0x8000)) {
            STOP = true;
            _sleep_(1000);
            load_map();
            _sleep_(140);
        }
        if ((GetAsyncKeyState(VK_CONTROL) & 0x8000) && (GetAsyncKeyState('T') & 0x8000)) {
            STOP = true;
            _sleep_(1000);
            import_obj();
            _sleep_(140);
        }
    }
    if (GetAsyncKeyState(VK_NUMPAD1) & 0x8000) {
            gamemode = (gamemode == 1) ? 2 : 1;
            buffer5.clear();
            buffer4.clear();
            // if (gamemode == 2) {
            // edges.push_back(buffer5);
            // vector<point> object1;
            // objects.push_back(object1);
            // filled = 1;
            // }
            _sleep_(140);
            clear();
        }
    _sleep_(6);

    }
}

// COORD mouse_click(HANDLE& mouse2) {
//     INPUT_RECORD irinBuff[128];
//     DWORD cnumread;

//     if (simulating == 1) {
//         if (mouse_toggle && gamemode == 1) {
        
//         DWORD numEvents = 0;

//         GetNumberOfConsoleInputEvents(mouse2, &numEvents);

//     if (numEvents > 0) { 
//         if (ReadConsoleInput(mouse2, irinBuff, 128, &cnumread)) {
//             for (int i = 0; i < cnumread; i++) {
//                 if (irinBuff[i].EventType == MOUSE_EVENT) {
//                     MOUSE_EVENT_RECORD mer = irinBuff[i].Event.MouseEvent;

//                     if (mer.dwEventFlags == 0) {
//                         if (mer.dwButtonState == FROM_LEFT_1ST_BUTTON_PRESSED) 
//          {
//         int x = mer.dwMousePosition.X;
//         int y = mer.dwMousePosition.Y;

//         return {x, y};
//         }
//                     }
//                 }
//             }
//         }
//     }
//     return {-1, -1};
// }}
// }
void draw_lines(vector<point>& ac, int ind) {
    
  vector<vector<int>>& h = edges[ind];
    for (int i = 0; i <= h.size() - 1; i++) { 

        
        if (ac[h[i][0]].edind == -1 || ac[h[i][0]].edind == -1) {
        ac[h[i][0]].edind = ind;
        ac[h[i][1]].edind = ind;
        }
         if (ac[h[i][0]].dcoords.size() < 2) {std::cout << "!!!!!!!!!!!!";continue;}
         if (ac[h[i][1]].dcoords.size() < 2) {std::cout << "!!!!!!!!!!!!";continue;}
         if ((ac[h[i][0]].tag == 0) && (ac[h[i][1]].tag == 0)) {continue;}
            float& y1 = ac[h[i][0]].dcoords[0];
            float& x1 = ac[h[i][0]].dcoords[1];
            float& y2 = ac[h[i][1]].dcoords[0];
            float& x2 = ac[h[i][1]].dcoords[1];
            
            float len = sqrt(pow(y2 - y1, 2) + pow(x2 - x1, 2));
         if (len == 0) continue;
            float vectory = (y2 - y1) / len;
            float vectorx = (x2 - x1) / len;
        
     //  for (int j = 0; j <= ac.size() - 1; j++) {
     //   if (i < ac.size() - 1) {
        // if (ac[j].coords == ac[i].coords) {continue;}
        
        // float cy1 = ac[i].coords[0];
        // float cx1 = ac[i].coords[1];
        // float cz1 = ac[i].coords[2];

        // float cy2 = ac[j].coords[0];
        // float cx2 = ac[j].coords[1];
        // float cz2 = ac[j].coords[2];

        // float dx = cx2 - cx1;
        // float dy = cy2 - cy1;
        // float dz = cz2 - cz1;

        // float sum = abs(cy2 - cy1) + abs(cx2 - cx1) + abs(cz2 - cz1);

        // float test_len = pow(cy2 - cy1, 2) + pow(cx2 - cx1, 2) + pow(cz2 - cz1, 2);

        // if (test_len > 40) {continue;}
        // float y1 = ac[i].dcoords[0];
        // float x1 = ac[i].dcoords[1];

        // float y2 = ac[j].dcoords[0];
        // float x2 = ac[j].dcoords[1];


        // float len = sqrt(pow(y2 - y1, 2) + pow(x2 - x1, 2));
        // float vectory = (y2 - y1) / len;
        // float vectorx = (x2 - x1) / len;
        for (int t = 1; t < len - 1; t++) {
            point new_point; 
            new_point.coords = {round(y1 + (vectory * t)), round(x1 + (vectorx * t))};
            lines.push_back(new_point);
        } 
    }
    // } else if (i == ac.size() - 1) {
    //     int y1 = ac[i].dcoords[0];
    //     int x1 = ac[i].dcoords[1];

    //     int y2 = ac[0].dcoords[0];
    //     int x2 = ac[0].dcoords[1];

        

    //     float len = sqrt(pow(y2 - y1, 2) + pow(x2 - x1, 2));
    //     float vectory = (y2 - y1) / len;
    //     float vectorx = (x2 - x1) / len;
    //     for (int j = 0; j < len; j++) {
    //         point new_point; 
    //         new_point.coords.push_back(round(y1 + (vectory * j)));
    //         new_point.coords.push_back(round(x1 + (vectorx * j)));
    //         lines.push_back(new_point);
    //     } 
    // }
    }

// }
vector<vector<int>> map (
    SCREEN_SIZE_Y, vector<int> (
        SCREEN_SIZE_X, 0
    )
);


void simulate(vector<point>& cube) {
    timeBeginPeriod(1);
    // HANDLE mouse2 = GetStdHandle(STD_INPUT_HANDLE);

    // DWORD prevmode;

    // GetConsoleMode(mouse2, &prevmode);

    // DWORD newmode = prevmode | ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS;
    // newmode &= ~ENABLE_QUICK_EDIT_MODE;
    // SetConsoleMode(mouse2, newmode);
    int fps_display = 0;
    int fps_counter = 0;

    auto then = std::chrono::high_resolution_clock::now();
    thread key_input(listener);
    thread mouse_input(mouse_move, std::ref(cube));
    while (simulating == 1) {
        if (!STOP) {
       if (gamemode == 1) {
        
        
        lines.clear();
        return_cursor();
        clear();
        // std::lock_guard<std::mutex> lock(engine_mutex);
        // rotate(cube, 1);
        // pivot_buffer.clear();
        for (int ind = 0; ind < objects.size(); ind++) {
        for (point& i : objects[ind]) {
            convert(i, ind);   
                     
        }
    }

        auto now = std::chrono::high_resolution_clock::now();

        fps_counter++;
        auto difference = std::chrono::duration_cast<std::chrono::milliseconds>(now - then).count();


        if (abs(difference) >= 1000) {
            fps_display = fps_counter;
            delta_time = 30 / fps_counter;
            fps_counter = 0;
            then = now;
        }

        // std::cout << " || " << "x: " <<  cam_pos_x << " || " << "y: " <<  cam_pos_y << " || " <<  "z: " <<  cam_pos_z << " || " <<  "pitch: " << pitch << " || " <<  "yaw: " <<  yaw << " || ";
        // rotate(cube, 2);
        // rotate(objects[0], 2);
        // rotate_object(10, objects[0]);

        
        
        for (int i = 0; i < objects.size(); i++) {
            draw_lines(objects[i], i);
        }
        for (point& j : lines) {
            render_lines(j);
        }

        

        
    
        render();
        string temp1 = "";
        set_cursor({0, (SHORT)(SCREEN_SIZE_Y + 4)});
        // for (vector<vector<int>>& t : edges) {
        //     for (vector<int>& p : t) {
        //         std::cout << p[0] << "  " << p[1] << " || ";
        //     }
        // }
        point t;
        if (VM1.size() == 1) {
            t = VM1[0][0];
        }
        cout << "----======DEBUG======----" << "\n"
 << "state1 : " << edit_mode << " || "
 << "state2 : " << r_angle << " || " 
 << "state3 : " << VM2.size() << "   " <<  edges.back().back()[1] << " || " << "\n" << "yaw: " << yaw << "                    " <<"\n" << "pitch: " << pitch << "              " << "\n"
 << "edges size: " << 12 << "             " << "\n"
 << "___ " << cam_pos_z << "              "
 << "fps: " << fps_display << "              " << "state1: " << temp1 << "                  ";
        _sleep_(15);
       }
    
       if (gamemode == 2) {
        // COORD new_coord = mouse_click(mouse2);
        // if ((new_coord.X != -1) && (new_coord.Y != -1)) {
        //     int x = new_coord.X;
        //     int y = new_coord.X;
        //     map[0][0] = 1;


        //     display[0][0] = 1;
        return_cursor();
        render();
        // }
        _sleep_(100);
       }
    } else {_sleep_(200);}
    }
    key_input.join();
    mouse_input.join();
    timeEndPeriod(1);
}

int main() {
    
    HANDLE hOut3 = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD wn;
    if (GetConsoleMode(hOut3, &wn)) {
        SetConsoleMode(hOut3, wn | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }



    point point1;
    point point2;
    point point3;
    point point4;
    point point5;
    point point6;
    point point7;
    point point8;
    point PIVOT;

    point1.coords = {4, 4, 4};
    point2.coords = {4, 10, 4};
    point3.coords = {4, 10, 10};
    point4.coords = {4, 4, 10};
    point5.coords = {10, 4, 4};
    point6.coords = {10, 10, 4};
    point7.coords = {10, 10, 10};
    point8.coords = {10, 4, 10};
    PIVOT.coords = {7, 7, 7};
    PIVOT.tag = 3;

    point8.ptr = &PIVOT;

    


    vector<point> cube = {PIVOT, point1, point2, point3, point4, point5, point6, point7, point8};
    objects.push_back(cube);

    simulate(cube);
    return 0;
}