#include <fxcg/display.h>
#include <fxcg/keyboard.h>

struct OptionalDouble {
    double value;
    bool has_value;
};

// Converts a text string like "-12.34" into a double
double str_to_double(const char* str) {
    double result = 0.0;
    double sign = 1.0;
    int i = 0;

    if (str[0] == '-') {
        sign = -1.0;
        i++;
    }

    // Whole number part
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10.0 + (str[i] - '0');
        i++;
    }

    // Decimal part
    if (str[i] == '.') {
        i++;
        double divisor = 10.0;
        while (str[i] >= '0' && str[i] <= '9') {
            result += (str[i] - '0') / divisor;
            divisor *= 10.0;
            i++;
        }
    }

    return result * sign;
}

// Converts a double into text (up to 4 decimal places, strips trailing zeros)
void double_to_str(double num, char* out) {
    int i = 0;
    if (num < 0) {
        out[i++] = '-';
        num = -num;
    }

    // Round to 4 decimal places
    long long scaled = (long long)(num * 10000.0 + 0.5);
    long long whole = scaled / 10000;
    int frac = (int)(scaled % 10000);

    // Convert whole part
    if (whole == 0) {
        out[i++] = '0';
    } else {
        char temp[16];
        int t = 0;
        while (whole > 0) {
            temp[t++] = '0' + (whole % 10);
            whole /= 10;
        }
        while (t > 0) {
            out[i++] = temp[--t];
        }
    }

    // Convert decimal part if non-zero
    if (frac > 0) {
        out[i++] = '.';
        char ftemp[4];
        ftemp[0] = '0' + (frac / 1000) % 10;
        ftemp[1] = '0' + (frac / 100) % 10;
        ftemp[2] = '0' + (frac / 10) % 10;
        ftemp[3] = '0' + (frac % 10);

        int last = 3;
        while (last > 0 && ftemp[last] == '0') last--; // Strip trailing zeros
        for (int j = 0; j <= last; j++) {
            out[i++] = ftemp[j];
        }
    }

    out[i] = '\0';
}

// Prints text at (x, y) and returns how many characters were printed
int print(int x, int y, const char* text, int color = TEXT_COLOR_BLACK) {
    char padded[64];
    padded[0] = ' ';
    padded[1] = ' ';
    int i = 0;
    while (text[i] != '\0' && i < 60) {
        padded[i + 2] = text[i];
        i++;
    }
    padded[i + 2] = '\0';
    PrintXY(x, y, padded, TEXT_MODE_NORMAL, color);
    Bdisp_PutDisp_DD();
    return i;
}

// Reads a decimal number at (x, y); sets has_value = false if left blank
OptionalDouble input_double(int x, int y, const char* prompt) {
    int prompt_len = print(x, y, prompt);
    int input_x = x + prompt_len;

    char text[16] = "";
    int len = 0;
    bool has_dot = false;
    int key;

    while (true) {
        char display[20];
        for (int i = 0; i < len; i++) display[i] = text[i];
        display[len] = ' ';
        display[len + 1] = ' ';
        display[len + 2] = '\0';
        print(input_x, y, display);

        GetKey(&key);

        if (key == KEY_CTRL_EXE) {
            break;
        }
        else if (key == KEY_CTRL_DEL && len > 0) {
            if (text[len - 1] == '.') has_dot = false;
            text[--len] = '\0';
        }
        else if (key >= KEY_CHAR_0 && key <= KEY_CHAR_9 && len < 12) {
            text[len++] = (char)key;
            text[len] = '\0';
        }
        else if (key == KEY_CHAR_DP && !has_dot && len < 11) {
            text[len++] = '.';
            text[len] = '\0';
            has_dot = true;
        }
        else if ((key == KEY_CHAR_MINUS || key == 0x87) && len == 0) {
            text[len++] = '-';
            text[len] = '\0';
        }
    }

    if (len == 0 || (len == 1 && (text[0] == '-' || text[0] == '.'))) {
        print(input_x, y, "No input", TEXT_COLOR_BLUE);
        return {0.0, false};
    }

    return {str_to_double(text), true};
}
double my_sqrt(double n) {
    if (n <= 0.0) return 0.0; // Avoid negative numbers or divide-by-zero
    double guess = n;
    for (int i = 0; i < 20; i++) {
        guess = 0.5 * (guess + (n / guess));
    }
    return guess;
}

int main() {
    Bdisp_AllClr_VRAM();
    print(1, 1, "Suvat solver!");

    OptionalDouble s = input_double(1, 3, "S: ");
    OptionalDouble u = input_double(1, 4, "U: ");
    OptionalDouble v = input_double(1, 5, "V: ");
    OptionalDouble a = input_double(1, 6, "A: ");
    OptionalDouble t = input_double(1, 7, "T: ");

    char s_result[20];
    char u_result[20];
    char v_result[20];
    char a_result[20];
    char t_result[20];
    

    if (!s.has_value && u.has_value && v.has_value && !a.has_value && t.has_value) {
        double result_s = 0.5 * (u.value + v.value) * t.value;
        double_to_str(result_s, s_result);

        double result_a = (v.value - u.value) / t.value;
        double_to_str(result_a, a_result);

        Bdisp_AllClr_VRAM();
        int pos_s = print(1, 1, "S = ", TEXT_COLOR_RED);
        print(1 + pos_s, 1, s_result, TEXT_COLOR_BLUE);

        int pos_a = print(1, 2, "A = ", TEXT_COLOR_RED);
        print(1 + pos_a, 2, a_result, TEXT_COLOR_BLUE);
    }

    else if (s.has_value && u.has_value && v.has_value && !a.has_value && !t.has_value) {
        double result_a = ((v.value*v.value)-(u.value*u.value))/(2*s.value);
        double_to_str(result_a,a_result);
       

        double result_t = (2*s.value)/(v.value+u.value);
        double_to_str(result_t,t_result);

        Bdisp_AllClr_VRAM();
        int pos_a = print(1, 1, "A = ", TEXT_COLOR_RED);
        print(1 + pos_a, 1, a_result, TEXT_COLOR_BLUE);

        int pos_t = print(1, 2, "T = ", TEXT_COLOR_RED);
        print(1 + pos_t, 2, t_result, TEXT_COLOR_BLUE);
    }

    else if (s.has_value && !u.has_value && v.has_value && a.has_value && !t.has_value) {
        double u_to_square = (v.value*v.value)-(2*a.value*s.value);
        if (u_to_square < 0.0) {
            print(1,8,"Sorry love I can't do complex nums (-ve sqr)");
        }
        else {
            double result_u = my_sqrt(u_to_square);
            double_to_str(result_u,u_result);

            double result_t = (v.value-result_u)/a.value;
            double_to_str(result_t,t_result);

            Bdisp_AllClr_VRAM();
            int pos_u = print(1, 1, "U = ", TEXT_COLOR_RED);
            print(1 + pos_u, 1, u_result, TEXT_COLOR_BLUE);

            int pos_t = print(1, 2, "T = ", TEXT_COLOR_RED);
            print(1 + pos_t, 2, t_result, TEXT_COLOR_BLUE);
        }

        
    }

    else if (s.has_value && !u.has_value && !v.has_value && a.has_value && t.has_value) {
        double result_u = (s.value-(0.5*a.value*(t.value*t.value)));
        double_to_str(result_u, u_result);

        double result_v = (s.value+(0.5*a.value*(t.value*t.value)));
        double_to_str(result_v, v_result);

        Bdisp_AllClr_VRAM();
        int pos_u = print(1, 1, "U = ", TEXT_COLOR_RED);
        print(1 + pos_u, 1, u_result, TEXT_COLOR_BLUE);

        int pos_v = print(1, 2, "V = ", TEXT_COLOR_RED);
        print(1 + pos_v, 2, v_result, TEXT_COLOR_BLUE);
    }

    else if (!s.has_value && !u.has_value && v.has_value && a.has_value && t.has_value) {
        double result_s = (v.value*t.value)-(0.5*a.value*(t.value*t.value));
        double_to_str(result_s, s_result);

        double result_u = v.value-(a.value*t.value);
        double_to_str(result_u, u_result);

        Bdisp_AllClr_VRAM();
        int pos_s = print(1, 1, "S = ", TEXT_COLOR_RED);
        print(1 + pos_s, 1, s_result, TEXT_COLOR_BLUE);

        int pos_u = print(1, 2, "U = ", TEXT_COLOR_RED);
        print(1 + pos_u, 2, u_result, TEXT_COLOR_BLUE);
    }

    else if (s.has_value && u.has_value && !v.has_value && a.has_value && !t.has_value) {
        double v_to_square = (u.value*u.value)+(2*a.value*s.value);
        if (v_to_square < 0.0) {
            print(1,8,"Sorry love I can't do complex nums (-ve sqr)");
        }
        else {
            double result_v = my_sqrt(v_to_square);
            double_to_str(result_v,v_result);
        }

        double result_t = (v.value-u.value)/a.value;
        double_to_str(result_t,t_result);

        Bdisp_AllClr_VRAM();
        int pos_v = print(1, 1, "V = ", TEXT_COLOR_RED);
        print(1 + pos_v, 1, v_result, TEXT_COLOR_BLUE);

        int pos_t = print(1, 2, "T = ", TEXT_COLOR_RED);
        print(1 + pos_t, 2, t_result, TEXT_COLOR_BLUE);
    }

    else if (s.has_value && u.has_value && !v.has_value && !a.has_value && t.has_value) {
        double result_v = ((2*s.value)/t.value)-u.value;
        double_to_str(result_v, v_result);

        double result_a = (s.value-(u.value*t.value))/(0.5*(t.value*t.value));
        double_to_str(result_a, a_result);

        Bdisp_AllClr_VRAM();
        int pos_v = print(1, 1, "V = ", TEXT_COLOR_RED);
        print(1 + pos_v, 1, v_result, TEXT_COLOR_BLUE);

        int pos_a = print(1, 2, "A = ", TEXT_COLOR_RED);
        print(1 + pos_a, 2, a_result, TEXT_COLOR_BLUE);
    }

    else if (s.has_value && !u.has_value && v.has_value && !a.has_value && t.has_value) {
        double result_u = ((2*s.value)/t.value)-v.value;
        double_to_str(result_u, u_result);

        double result_a = ((v.value*t.value)-s.value)/(0.5*(t.value*t.value));
        double_to_str(result_a, a_result);

        Bdisp_AllClr_VRAM();
        int pos_u = print(1, 1, "U = ", TEXT_COLOR_RED);
        print(1 + pos_u, 1, u_result, TEXT_COLOR_BLUE);

        int pos_a = print(1, 2, "A = ", TEXT_COLOR_RED);
        print(1 + pos_a, 2, a_result, TEXT_COLOR_BLUE);
    }

    else if (!s.has_value && u.has_value && v.has_value && a.has_value && !t.has_value) {
        double result_s = ((v.value*v.value)-(u.value*u.value))/(2*a.value);
        double_to_str(result_s, s_result);

        double result_t = (v.value-u.value)/a.value;
        double_to_str(result_t, t_result);

        Bdisp_AllClr_VRAM();
        int pos_s = print(1, 1, "S = ", TEXT_COLOR_RED);
        print(1 + pos_s, 1, s_result, TEXT_COLOR_BLUE);

        int pos_t = print(1, 2, "T = ", TEXT_COLOR_RED);
        print(1 + pos_t, 2, t_result, TEXT_COLOR_BLUE);
    }

    else if (!s.has_value && u.has_value && !v.has_value && a.has_value && t.has_value) {
        double result_s = (u.value*t.value)+(0.5*(a.value*(t.value*t.value)));
        double_to_str(result_s, s_result);

        double result_v = u.value+(a.value*t.value);
        double_to_str(result_v, v_result);

        Bdisp_AllClr_VRAM();
        int pos_s = print(1, 1, "S = ", TEXT_COLOR_RED);
        print(1 + pos_s, 1, s_result, TEXT_COLOR_BLUE);

        int pos_v = print(1, 2, "V = ", TEXT_COLOR_RED);
        print(1 + pos_v, 2, v_result, TEXT_COLOR_BLUE);
    }

    else {
        print(1, 8, "3 inputs needed", TEXT_COLOR_RED);
    }

    int key;
    while (true) {
        GetKey(&key);
        if (key == KEY_CTRL_EXIT) break;
    }

    return 0;
}
