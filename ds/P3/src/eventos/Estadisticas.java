package eventos;

import alteraciones.Alteracion;
import arena.Criatura;
import arena.Entrenador;

public class Estadisticas extends ObservadorConsola {

  private int turnos;
  private int danhoTotal;
  private int pocionesUsadas;
  private int debilitadas;

  @Override
  public void inicioTurno (int turno, Entrenador e) { turnos = turno; }

  @Override
  public void danhoRecibido (Criatura c, int danho) { danhoTotal += danho; }

  @Override
  public void danhoPorAlteracion (Criatura c, Alteracion a, int danho) { danhoTotal += danho; }

  @Override
  public void pocionUsada (Entrenador e, Criatura c) { pocionesUsadas++; }

  @Override
  public void criaturaDebilitada (Criatura c) { debilitadas++; }

  @Override
  public void finCombate (Entrenador ganador, int turnos) {
    escribir("======== ESTADÍSTICAS ========");
    escribir("Turnos: " + this.turnos);
    escribir("Daño total: " + danhoTotal);
    escribir("Pociones usadas: " + pocionesUsadas);
    escribir("Criaturas debilitadas: " + debilitadas);
  }

  // Getters
  public int getTurnos () { return this.turnos; }
  public int getDanhoTotal () { return this.danhoTotal; }
  public int getPocionesUsadas () { return this.pocionesUsadas; }
  public int getDebilitadas () { return this.debilitadas; }
}
