package e1;

public enum Casa {

  GRYFFINDOR, SLYTHERIN, HUFFLEPUFF, RAVENCLAW;

  @Override
  public String toString () {
    return name().charAt(0) + name().substring(1).toLowerCase();
  }
}
