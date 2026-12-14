package e1;

import static org.junit.jupiter.api.Assertions.assertEquals;
import org.junit.jupiter.api.Test;

import e1.integrantes.Conserje;
import e1.integrantes.Docente;
import e1.integrantes.Estudiante;
import e1.integrantes.Fantasma;
import e1.integrantes.Guardabosque;

class IntegranteTest {

    @Test
    void casaToString() {
        assertEquals("Gryffindor", Casa.GRYFFINDOR.toString());
        assertEquals("Slytherin", Casa.SLYTHERIN.toString());
        assertEquals("Hufflepuff", Casa.HUFFLEPUFF.toString());
        assertEquals("Ravenclaw", Casa.RAVENCLAW.toString());
    }

    @Test
    void asignaturaToString() {
        assertEquals("Historia", Asignatura.HISTORIA.toString());
        assertEquals("Transformaciones", Asignatura.TRANSFORMACIONES.toString());
        assertEquals("Defensa", Asignatura.DEFENSA.toString());
        assertEquals("Herbología", Asignatura.HERBOLOGIA.toString());
        assertEquals("Pociones", Asignatura.POCIONES.toString());
    }

    @Test
    void gettersYSetters() {
        Estudiante e = new Estudiante();
        e.setNombre("Hermione");
        e.setApellido("Granger");
        e.setEdad(13);
        e.setHorrocruxes(3);
        e.setCasa(Casa.GRYFFINDOR);

        assertEquals("Hermione", e.getNombre());
        assertEquals("Granger", e.getApellido());
        assertEquals(13, e.getEdad());
        assertEquals(3, e.getHorrocruxes());
        assertEquals(Casa.GRYFFINDOR, e.getCasa());
    }

    @Test
    void estudianteCalcularRecompensa() {
        Estudiante hermione = new Estudiante();
        hermione.setCasa(Casa.GRYFFINDOR);
        hermione.setHorrocruxes(3);
        assertEquals(270.0, hermione.calcularRecompensa());

        Estudiante slytherin = new Estudiante();
        slytherin.setCasa(Casa.SLYTHERIN);
        slytherin.setHorrocruxes(1);
        assertEquals(180.0, slytherin.calcularRecompensa());
    }

    @Test
    void estudianteGetCategoria() {
        Estudiante hermione = new Estudiante();
        hermione.setCasa(Casa.GRYFFINDOR);
        assertEquals("Estudiante de Gryffindor", hermione.getCategoria());
    }

    @Test
    void fantasmaCalcularRecompensa() {
        Fantasma baron = new Fantasma();
        baron.setCasa(Casa.SLYTHERIN);
        baron.setHorrocruxes(1);
        assertEquals(160.0, baron.calcularRecompensa());

        Fantasma otro = new Fantasma();
        otro.setCasa(Casa.RAVENCLAW);
        otro.setHorrocruxes(2);
        assertEquals(160.0, otro.calcularRecompensa());
    }

    @Test
    void fantasmaGetCategoria() {
        Fantasma baron = new Fantasma();
        baron.setCasa(Casa.SLYTHERIN);
        assertEquals("Fantasma de Slytherin", baron.getCategoria());
    }

    @Test
    void docenteCalcularRecompensa() {
        Docente mcgonagall = new Docente();
        mcgonagall.setAsignatura(Asignatura.TRANSFORMACIONES);
        mcgonagall.setHorrocruxes(1);
        assertEquals(50.0, mcgonagall.calcularRecompensa());

        Docente snape = new Docente();
        snape.setAsignatura(Asignatura.DEFENSA);
        snape.setHorrocruxes(2);
        assertEquals(75.0, snape.calcularRecompensa());
    }

    @Test
    void docenteCalcularSalario() {
        Docente docente = new Docente();

        docente.setAsignatura(Asignatura.DEFENSA);
        assertEquals(500, docente.calcularSalario());

        docente.setAsignatura(Asignatura.TRANSFORMACIONES);
        assertEquals(400, docente.calcularSalario());

        docente.setAsignatura(Asignatura.POCIONES);
        assertEquals(350, docente.calcularSalario());

        docente.setAsignatura(Asignatura.HERBOLOGIA);
        assertEquals(250, docente.calcularSalario());

        docente.setAsignatura(Asignatura.HISTORIA);
        assertEquals(200, docente.calcularSalario());
    }

    @Test
    void docenteGetCategoria() {
        Docente snape = new Docente();
        snape.setAsignatura(Asignatura.DEFENSA);
        assertEquals("Docente de Defensa", snape.getCategoria());
    }

    @Test
    void conserjeCalcular() {
        Conserje filch = new Conserje();
        filch.setHorrocruxes(0);
        assertEquals(0.0, filch.calcularRecompensa());
        assertEquals("Conserje", filch.getCategoria());

        filch.setNocturnidad(true);
        assertEquals(160.0, filch.calcularSalario());

        filch.setNocturnidad(false);
        assertEquals(150.0, filch.calcularSalario());
    }

    @Test
    void guardabosqueCalcular() {
        Guardabosque hagrid = new Guardabosque();
        hagrid.setHorrocruxes(2);
        assertEquals(150.0, hagrid.calcularRecompensa());
        assertEquals("Guardabosques", hagrid.getCategoria());

        hagrid.setNocturnidad(true);
        assertEquals(180.0, hagrid.calcularSalario());

        hagrid.setNocturnidad(false);
        assertEquals(170.0, hagrid.calcularSalario());
    }
}
