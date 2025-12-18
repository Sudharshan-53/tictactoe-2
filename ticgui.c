#include <gtk/gtk.h>
#include <stdio.h>

// Global variables
char board[3][3];
char currentPlayer = 'X';
GtkWidget *buttons[3][3];
GtkWidget *status_label;
GtkWidget *window;
GtkWidget *stack; 
GtkWidget *result_label;

void apply_style() {
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider,
        "window { background-color: #1a1a2e; }" /* Darker, modern background */
        "label { color: #ffffff; font-family: 'Segoe UI', sans-serif; }"
        
        /* Home Screen Styling */
        ".home-title { font-size: 70px; color: #00d2ff; margin-bottom: 50px; text-shadow: 4px 4px #9d00ff; font-weight: 900; }"
        
        /* Start Game Button */
        ".btn-start { "
        "   background-color: #9d00ff; color: white; font-size: 32px; padding: 25px 50px; "
        "   border-radius: 20px; border: none; font-weight: 800; "
        "   border-bottom: 6px solid #6a00ad; transition: all 150ms ease; "
        "}"
        ".btn-start:hover { background-color: #af33ff; margin-top: -2px; border-bottom-width: 8px; }"
        ".btn-start:active { border-bottom-width: 0px; margin-top: 6px; }"
        
        /* Game Grid Buttons (The Tic Tac Toe Squares) */
        ".grid-button { "
        "   background-image: none; "
        "   background-color: #16213e; "
        "   border-radius: 12px; "
        "   border: 3px solid #0f3460; "
        "   transition: all 200ms ease; "
        "}"
        ".grid-button label { color: #e94560; font-size: 64px; font-weight: 900; }"
        ".grid-button:hover { background-color: #0f3460; border-color: #e94560; }"
        ".grid-button:disabled { background-color: #1a1a2e; opacity: 1.0; }" /* Keep colors bright even when clicked */
        
        /* Replay Button (Vibrant Mint) */
        ".btn-replay { "
        "   background-color: #00f5d4; color: #1a1a2e; padding: 20px 40px; border-radius: 15px; "
        "   border: none; border-bottom: 6px solid #00bbbb; "
        "   font-size: 24px; font-weight: 800; "
        "   transition: all 100ms ease; "
        "}"
        ".btn-replay:hover { background-color: #33ffde; border-bottom-width: 8px; margin-top: -2px; }"
        ".btn-replay:active { border-bottom-width: 0px; margin-top: 6px; }"

        /* Menu Button (Vibrant Coral) */
        ".btn-home { "
        "   background-color: #ff5400; color: white; padding: 20px 40px; border-radius: 15px; "
        "   border: none; border-bottom: 6px solid #c93d00; "
        "   font-size: 24px; font-weight: 800; "
        "   transition: all 100ms ease; "
        "}"
        ".btn-home:hover { background-color: #ff7433; border-bottom-width: 8px; margin-top: -2px; }"
        ".btn-home:active { border-bottom-width: 0px; margin-top: 6px; }"
        
        ".win-label { font-size: 55px; color: #fee440; margin-bottom: 30px; text-shadow: 3px 3px #000; font-weight: 900; }"
        ".status-text { font-size: 24px; font-weight: bold; color: #00d2ff; }", -1, NULL);
    
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
}

void switch_to_screen(const char *name) {
    gtk_stack_set_visible_child_name(GTK_STACK(stack), name);
}

void reset_logic() {
    currentPlayer = 'X';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
            gtk_button_set_label(GTK_BUTTON(buttons[i][j]), " ");
            gtk_widget_set_sensitive(buttons[i][j], TRUE);
        }
    }
    gtk_label_set_text(GTK_LABEL(status_label), "Player X's Turn");
}

int check_winner() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) return 1;
        if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) return 1;
    }
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) return 1;
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) return 1;
    return 0;
}

void on_button_clicked(GtkWidget *widget, gpointer data) {
    int index = GPOINTER_TO_INT(data);
    int r = index / 3, c = index % 3;

    if (board[r][c] == ' ') {
        board[r][c] = currentPlayer;
        gtk_button_set_label(GTK_BUTTON(widget), (currentPlayer == 'X') ? "X" : "O");
        gtk_widget_set_sensitive(widget, FALSE);

        if (check_winner()) {
            char result[32];
            sprintf(result, "PLAYER %c WINS!", currentPlayer);
            gtk_label_set_text(GTK_LABEL(result_label), result);
            switch_to_screen("end");
        } else {
            int draw = 1;
            for(int i=0; i<3; i++) for(int j=0; j<3; j++) if(board[i][j] == ' ') draw = 0;
            if (draw) {
                gtk_label_set_text(GTK_LABEL(result_label), "IT'S A DRAW!");
                switch_to_screen("end");
            } else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
                char turn[32];
                sprintf(turn, "Player %c's Turn", currentPlayer);
                gtk_label_set_text(GTK_LABEL(status_label), turn);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);
    apply_style();

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Tic Tac Toe: Vibrant Edition");
    gtk_window_set_default_size(GTK_WINDOW(window), 480, 640);
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(stack), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT);
    gtk_container_add(GTK_CONTAINER(window), stack);

    // --- HOME SCREEN ---
    GtkWidget *home_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_valign(home_box, GTK_ALIGN_CENTER);
    GtkWidget *title = gtk_label_new("TIC TAC TOE");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "home-title");
    GtkWidget *start_btn = gtk_button_new_with_label("START GAME");
    gtk_style_context_add_class(gtk_widget_get_style_context(start_btn), "btn-start");
    gtk_widget_set_halign(start_btn, GTK_ALIGN_CENTER);
    g_signal_connect_swapped(start_btn, "clicked", G_CALLBACK(switch_to_screen), "game");
    
    gtk_box_pack_start(GTK_BOX(home_box), title, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(home_box), start_btn, FALSE, FALSE, 10);
    gtk_stack_add_named(GTK_STACK(stack), home_box, "home");

    // --- GAME SCREEN ---
    GtkWidget *game_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    status_label = gtk_label_new("Player X's Turn");
    gtk_style_context_add_class(gtk_widget_get_style_context(status_label), "status-text");
    
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 15);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 15);
    gtk_widget_set_margin_start(grid, 30);
    gtk_widget_set_margin_end(grid, 30);
    
    for (int i = 0; i < 9; i++) {
        buttons[i/3][i%3] = gtk_button_new_with_label(" ");
        gtk_style_context_add_class(gtk_widget_get_style_context(buttons[i/3][i%3]), "grid-button");
        g_signal_connect(buttons[i/3][i%3], "clicked", G_CALLBACK(on_button_clicked), GINT_TO_POINTER(i));
        gtk_grid_attach(GTK_GRID(grid), buttons[i/3][i%3], i%3, i/3, 1, 1);
    }
    gtk_box_pack_start(GTK_BOX(game_box), status_label, FALSE, FALSE, 30);
    gtk_box_pack_start(GTK_BOX(game_box), grid, TRUE, TRUE, 0);
    gtk_stack_add_named(GTK_STACK(stack), game_box, "game");

    // --- END SCREEN ---
    GtkWidget *end_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 40);
    gtk_widget_set_valign(end_box, GTK_ALIGN_CENTER);
    result_label = gtk_label_new("");
    gtk_style_context_add_class(gtk_widget_get_style_context(result_label), "win-label");

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 30);
    gtk_widget_set_halign(btn_row, GTK_ALIGN_CENTER);

    GtkWidget *restart_btn = gtk_button_new_with_label("REPLAY");
    gtk_style_context_add_class(gtk_widget_get_style_context(restart_btn), "btn-replay");
    g_signal_connect_swapped(restart_btn, "clicked", G_CALLBACK(reset_logic), NULL);
    g_signal_connect_swapped(restart_btn, "clicked", G_CALLBACK(switch_to_screen), "game");

    GtkWidget *home_btn = gtk_button_new_with_label("MENU");
    gtk_style_context_add_class(gtk_widget_get_style_context(home_btn), "btn-home");
    g_signal_connect_swapped(home_btn, "clicked", G_CALLBACK(reset_logic), NULL);
    g_signal_connect_swapped(home_btn, "clicked", G_CALLBACK(switch_to_screen), "home");

    gtk_box_pack_start(GTK_BOX(btn_row), restart_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), home_btn, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(end_box), result_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(end_box), btn_row, FALSE, FALSE, 0);
    gtk_stack_add_named(GTK_STACK(stack), end_box, "end");

    gtk_widget_show_all(window);
    reset_logic();
    gtk_main();
    return 0;
}
