import java.util.Scanner;
import java.io.File;
import java.io.FileNotFoundException;

class Solution {

    public static void main(String[] args) {
        System.out.println("AoC y26 d2");
        Solution solver = new Solution();
        // final String[] fileNames = new String[]{"example", "input"};
        final String[] fileNames = new String[]{"example"};
        for(final String fileName : fileNames) {
            int ans = solver.solve(fileName);
            System.out.println("Answer: " + ans);
        }
    }

    private String getInputByFileName(String fileName) throws FileNotFoundException {
        File file = new File(fileName);
        Scanner scanner = new Scanner(file);
        String input = scanner.nextLine();
        scanner.close();
        // file.close(); // TODO: Finnes denne metoden?
        return input;

    }

    // TODO: Implementer løsningen
    public int solve(String inputFileName) {
        // TODO: Hvordan ha Nice konstant deklarasjon med try-catch? Kaste exception videre opp?
        String input = "";
        try {
            input = getInputByFileName(inputFileName);
        } catch (FileNotFoundException e) {
            System.out.println("Kunne ikke finne fil ved navn " + inputFileName);
            e.printStackTrace();

        }
        System.out.println("Input: " + input);


        return -1;

    }

}
