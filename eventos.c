#include <gtk/gtk.h>
#include <stdio.h>

/* Manejador para el botón: imprime un saludo */
static void hello(GtkWidget *widget, gpointer data) {
    g_print("Hola - Evento de clic ejecutado\n");
}

/* Manejador para 'delete-event': ocurre cuando intentas cerrar la ventana */
static gboolean delete_event(GtkWidget *widget, GdkEvent *event, gpointer data) {
    g_print("delete event occurred\n");
    /* Cambia a TRUE si NO quieres que la ventana se cierre */
    return FALSE; 
}

/* Manejador para 'destroy': ocurre cuando la ventana se está destruyendo */
static void destroy(GtkWidget *widget, gpointer data) {
    g_print("destroy signal occurred\n");
    gtk_main_quit();
}

int main(int argc, char *argv[]) {
    GtkWidget *window;
    GtkWidget *button;

    /* Se pasan los valores del contexto de la línea de comando [1] */
    gtk_init(&argc, &argv);

    /* 1. Crear la ventana */
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Manejadores de Eventos");
    gtk_container_set_border_width(GTK_CONTAINER(window), 10);

    /* 2. Vincular señales de la ventana [1] */
    g_signal_connect(window, "delete-event", G_CALLBACK(delete_event), NULL);
    g_signal_connect(window, "destroy", G_CALLBACK(destroy), NULL);

    /* 3. Crear y vincular el botón [1] */
    button = gtk_button_new_with_label("Presiona para evento");
    g_signal_connect(button, "clicked", G_CALLBACK(hello), NULL);

    /* 4. Mostrar componentes */
    gtk_container_add(GTK_CONTAINER(window), button);
    gtk_widget_show_all(window);

    /* Iniciar el ciclo principal de eventos [4] */
    gtk_main();

    return 0;
}