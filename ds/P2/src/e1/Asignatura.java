package e1;

public enum Asignatura {

  HISTORIA, TRANSFORMACIONES, DEFENSA, HERBOLOGIA, POCIONES;

  @Override
  public String toString () {
    if (this == HERBOLOGIA) return "Herbología";
    return name().charAt(0) + name().substring(1).toLowerCase();
  }
}
