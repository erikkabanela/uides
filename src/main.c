#include "uides.h"

int main(){
    int window_width = 800;
    int window_height = 450;

    const char* window_title = "UIDES";

    printf("Searching for wallpaper...\n");
    int result_wallpaper = system("powershell -command \"(Get-ItemProperty 'HKCU:\\Control Panel\\Desktop' -Name Wallpaper).Wallpaper\" > wallpaper.txt");
    printf("Wallpaper successfully found, result: %d\n", result_wallpaper);

    char wallpaper_path[512];

    // if success: result_wallpaper == 0
    if(result_wallpaper == 0){
        FILE* file = fopen("wallpaper.txt", "r");

        if (!file) {
            perror("Failed to get wallpaper\n");
            return 1;
        }

        char old_wallpaper_path[512];
        if (fgets(wallpaper_path, sizeof(wallpaper_path), file)) {
            // Remove newline character if present
            wallpaper_path[strcspn(wallpaper_path, "\r\n")] = 0;
            printf("Wallpaper path: %s\n", wallpaper_path);
        }

        fclose(file);

        FILE* file2 = fopen("old_wallpaper.txt", "r");

        if (fgets(old_wallpaper_path, sizeof(old_wallpaper_path), file2)) {
            // Remove newline character if present
            old_wallpaper_path[strcspn(old_wallpaper_path, "\r\n")] = 0;
            printf("Old wallpaper path: %s\n", old_wallpaper_path);
        }

        fclose(file2);

        if(strcmp(wallpaper_path, old_wallpaper_path) != 0){
            printf("Matugen picking colors...\n");
            char command[128];
            snprintf(command, sizeof(command), "matugen -j hex image %s -t scheme-expressive > colors.json", wallpaper_path);

            int result_matugen = system(command);

            if (result_matugen != 0) {
                fprintf(stderr, "Command failed: %d\n", result_matugen);
            }
        }
    }

    unsigned int bg_color = 0;
    unsigned int fg_color = 0;
    unsigned int text_color = 0;

    parse_colors("colors.json", &bg_color, &fg_color, &text_color);

    SetConfigFlags(FLAG_MSAA_4X_HINT);

    InitWindow(window_width, window_height, window_title);

    Rectangle time_rect = { 0, 0, window_width - 100, window_height - 100 };

    int font_size = 170;

    Font my_font = LoadFontEx("../fonts/JetBrainsMono-Medium.ttf", font_size, NULL, 0);

    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);

    while(!WindowShouldClose()){
        now = time(NULL);
        local_time = localtime(&now);

        BeginDrawing();

        ClearBackground(GetColor(bg_color));

        time_rect.x = (window_width - time_rect.width) / 2;
        time_rect.y = (window_height - time_rect.height) / 2;

        DrawRectangleRounded(time_rect, 0.6f, 60, GetColor(fg_color));

        Vector2 text_size = MeasureTextEx(my_font, TextFormat("%d:%d:%d", local_time->tm_hour, local_time->tm_min, local_time->tm_sec), font_size, 0);

        int dynamic_width;
        if(local_time->tm_sec < 10){
            dynamic_width = window_width / 2 - text_size.x / 2 - 40;
        }
        else{
            dynamic_width = window_width / 2 - text_size.x / 2;
        }

        DrawTextEx(my_font, TextFormat("%02d:%02d:%02d", local_time->tm_hour, local_time->tm_min, local_time->tm_sec), 
                    (Vector2) { dynamic_width, 
                    window_height / 2 - text_size.y / 2 }, font_size, 0, GetColor(text_color));

        EndDrawing();
    }

    FILE* out = fopen("old_wallpaper.txt", "w+");
    fprintf(out, "%s", wallpaper_path);
    fclose(out);

    UnloadFont(my_font);

    CloseWindow();
}