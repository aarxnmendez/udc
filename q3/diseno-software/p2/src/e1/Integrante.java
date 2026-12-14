package e1;

public abstract class Integrante {

  private String nombre;
  private String apellido;
  private int edad;
  private int horrocruxes;

  public abstract double galeonesPorHorrocrux ();
  public abstract double calcularRecompensa ();
  public abstract String getCategoria ();

  // Getters
  public String getNombre () { return this.nombre; }
  public String getApellido () { return this.apellido; }
  public int getEdad () { return this.edad; }
  public int getHorrocruxes () { return this.horrocruxes; }

  // Setters
  public void setNombre (String nombre) { this.nombre = nombre; }
  public void setApellido (String apellido) { this.apellido = apellido; }
  public void setEdad (int edad) { this.edad = edad; }
  public void setHorrocruxes (int horrocruxes) {
    this.horrocruxes = horrocruxes;
  }
}
