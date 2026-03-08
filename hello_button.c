#include <gtk/gtk.h>

/* Esta es la rutina de atención (callback) que imprime el texto [1] */
static void print_hello (GtkWidget *widget, gpointer data) {
  g_print ("hello\n");
}

static void activate (GtkApplication *app, gpointer user_data) {
  GtkWidget *window;
  GtkWidget *button;

  /* Creamos la ventana de la aplicación [1, 3] */
  window = gtk_application_window_new (app);
  gtk_window_set_title (GTK_WINDOW (window), "Ventana con Boton");
  gtk_window_set_default_size (GTK_WINDOW (window), 400, 300);

  /* Creamos el botón con el texto registrado [1] */
  button = gtk_button_new_with_label ("Presiona aqui");

  /* Vinculamos la señal "clicked" con la función print_hello [1] */
  g_signal_connect (button, "clicked", G_CALLBACK (print_hello), NULL);

  /* Agregamos el botón al contenedor de la ventana y mostramos todo [1] */
  gtk_container_add (GTK_CONTAINER (window), button);
  gtk_widget_show_all (window);
}

int main (int argc, char **argv) {
  GtkApplication *app;
  int status;

  /* Vinculación de la aplicación con la señal activate [1] */
  app = gtk_application_new ("org.gtk.button_example", G_APPLICATION_FLAGS_NONE);
  g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);

   /* Monitoreo del estatus de la ejecución [1] */
  status = g_application_run (G_APPLICATION (app), argc, argv);
  g_object_unref (app);

  return status;
}