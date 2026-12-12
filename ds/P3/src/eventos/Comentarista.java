package eventos;

import arena.Criatura;
import arena.Entrenador;

// Ampliacion de la parte 3: reacciona a los acontecimientos sin tocar el combate
public class Comentarista extends ObservadorConsola {

  @Override
  public void criaturaDebilitada (Criatura c) {
    escribir("[Comentarista] ¡Qué golpe! " + c.getNombre() + " no puede más y abandona la arena.");
  }

  @Override
  public void finCombate (Entrenador ganador, int turnos) {
    escribir("[Comentarista] ¡Enhorabuena a " + ganador.getNombre() + "!");
  }
}
